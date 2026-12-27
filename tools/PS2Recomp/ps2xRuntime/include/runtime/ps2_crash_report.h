#pragma once

// When the game closes on an invalid access, says where in the log: module + offset, thread, and the return addresses on
// its stack. The offsets go with the symbols of the executable or of the renderer's module. Windows only; elsewhere the
// system writes its own report.
void ps2xInstallCrashReport();
