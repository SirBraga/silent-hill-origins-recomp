#include "ps2x/iop/card_writes.h"

#include <algorithm>
#include <condition_variable>
#include <cstdio>
#include <deque>
#include <fstream>
#include <map>
#include <mutex>
#include <thread>

namespace ps2x::iop
{
    namespace
    {
        struct Write
        {
            std::string path;
            size_t at = 0;
            std::vector<uint8_t> bytes;
        };

        struct Writer
        {
            std::mutex mutex;
            std::condition_variable work, idle;
            std::deque<Write> queue;
            std::map<std::string, std::vector<uint8_t>> images; // what each file holds once the writes taken so far are in it
            bool started = false, busy = false;

            // One file, the writes of one batch. When it cannot be opened for changes (removed meanwhile), it is made anew.
            static void store(const std::string &path, const std::vector<uint8_t> &image, const std::vector<const Write *> &writes)
            {
                {
                    std::fstream out(path, std::ios::binary | std::ios::in | std::ios::out);
                    for (const Write *w : writes)
                    {
                        out.seekp(static_cast<std::streamoff>(w->at));
                        out.write(reinterpret_cast<const char *>(w->bytes.data()), static_cast<std::streamsize>(w->bytes.size()));
                    }
                    if (out.flush())
                        return;
                }
                std::ofstream whole(path, std::ios::binary | std::ios::trunc);
                whole.write(reinterpret_cast<const char *>(image.data()), static_cast<std::streamsize>(image.size()));
                if (!whole.flush())
                    std::fprintf(stderr, "[memcard] could not write %s: the save is not in the file\n", path.c_str());
            }

            void run()
            {
                std::unique_lock<std::mutex> lock(mutex);
                for (;;)
                {
                    work.wait(lock, [&] { return !queue.empty(); });
                    std::deque<Write> batch;
                    batch.swap(queue);
                    std::map<std::string, std::vector<const Write *>> files;
                    for (const Write &w : batch)
                    {
                        std::vector<uint8_t> &image = images[w.path];
                        if (image.size() < w.at + w.bytes.size())
                            image.resize(w.at + w.bytes.size(), 0xFFu);
                        std::copy(w.bytes.begin(), w.bytes.end(), image.begin() + static_cast<std::ptrdiff_t>(w.at));
                        files[w.path].push_back(&w);
                    }
                    busy = true;
                    // `images` only changes here and in beginCardWrites, which waits for this to end.
                    lock.unlock();
                    for (const auto &[path, writes] : files)
                        store(path, images.find(path)->second, writes);
                    lock.lock();
                    busy = false;
                    if (queue.empty())
                        idle.notify_all();
                }
            }

            void finish(std::unique_lock<std::mutex> &lock)
            {
                idle.wait(lock, [&] { return queue.empty() && !busy; });
            }
        };

        // Never destroyed: its thread runs until the process ends.
        Writer &writer()
        {
            static Writer *const instance = new Writer;
            return *instance;
        }
    }

    void beginCardWrites(const std::string &path, const std::vector<uint8_t> &image)
    {
        Writer &w = writer();
        std::unique_lock<std::mutex> lock(w.mutex);
        w.finish(lock);
        w.images[path] = image;
    }

    void queueCardWrite(const std::string &path, size_t at, const uint8_t *data, size_t size)
    {
        Writer &w = writer();
        {
            std::lock_guard<std::mutex> lock(w.mutex);
            w.queue.push_back({path, at, std::vector<uint8_t>(data, data + size)});
            if (!w.started)
            {
                w.started = true;
                std::thread([&w] { w.run(); }).detach();
            }
        }
        w.work.notify_one();
    }

    void finishCardWrites()
    {
        Writer &w = writer();
        std::unique_lock<std::mutex> lock(w.mutex);
        w.finish(lock);
    }
}
