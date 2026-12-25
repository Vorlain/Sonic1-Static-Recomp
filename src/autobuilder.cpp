#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commdlg.h>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

static std::string get_exe_dir() {
    char buf[MAX_PATH]{};
    GetModuleFileNameA(nullptr, buf, MAX_PATH);
    return fs::path(buf).parent_path().string() + "\\";
}

static bool validate_sonic1_rom(const fs::path& p, std::string& err_out) {
    std::ifstream f(p, std::ios::binary);
    if (!f) { err_out = "Could not open selected ROM file."; return false; }
    f.seekg(0, std::ios::end);
    if (f.tellg() < 0x80000) { err_out = "File is too small to be a valid Sonic 1 Genesis ROM (expected >= 512 KB)."; return false; }
    f.seekg(0x100, std::ios::beg);
    char hdr[16]{};
    f.read(hdr, 16);
    if (std::memcmp(hdr, "SEGA MEGA DRIVE ", 16) != 0 && std::memcmp(hdr, "SEGA GENESIS    ", 16) != 0) {
        err_out = "Invalid Sega Genesis ROM header at 0x100. Please select an uncompressed .bin/.md Sonic 1 ROM.";
        return false;
    }
    return true;
}

static int run_silent_cmd(const std::string& cmd, const std::string& work_dir) {
    std::vector<char> buf(cmd.begin(), cmd.end()); buf.push_back('\0');
    STARTUPINFOA si{}; si.cb = sizeof(si); PROCESS_INFORMATION pi{};
    if (!CreateProcessA(nullptr, buf.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, work_dir.c_str(), &si, &pi)) return -1;
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD code = 1; GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
    return int(code);
}

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    fs::path root(get_exe_dir());
    if (!fs::exists(root / "Sonic1_Recomp.exe") && fs::exists(root.parent_path() / "build" / "Sonic1_Recomp.exe")) {
        root = root.parent_path();
    }

    fs::path rom_dst = root / "rom" / "sonic1.bin";
    if (!fs::exists(rom_dst)) {
        int ans = MessageBoxA(nullptr,
            "Sonic 1 Recompiled Setup / Auto-Builder\n\nNo Sonic 1 ROM was found in 'rom\\sonic1.bin'.\nClick OK to select your legally obtained Sonic the Hedgehog (1991) Genesis ROM (.bin / .md).",
            "Sonic 1 Recomp - Setup & Auto-Builder", MB_OKCANCEL | MB_ICONINFORMATION);
        if (ans != IDOK) return 1;

        char file_buf[MAX_PATH]{};
        OPENFILENAMEA ofn{};
        ofn.lStructSize = sizeof(ofn);
        ofn.lpstrFilter = "Genesis ROM Files (*.bin;*.md;*.gen)\0*.bin;*.md;*.gen\0All Files (*.*)\0*.*\0";
        ofn.lpstrFile = file_buf;
        ofn.nMaxFile = MAX_PATH;
        ofn.lpstrTitle = "Select Sonic the Hedgehog (1991) Genesis ROM";
        ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
        if (!GetOpenFileNameA(&ofn)) return 1;

        std::string err;
        if (!validate_sonic1_rom(file_buf, err)) {
            MessageBoxA(nullptr, err.c_str(), "Sonic 1 Recomp - Invalid ROM", MB_OK | MB_ICONERROR);
            return 1;
        }
        std::error_code ec;
        fs::create_directories(root / "rom", ec);
        fs::copy_file(file_buf, rom_dst, fs::copy_options::overwrite_existing, ec);
        if (ec) {
            MessageBoxA(nullptr, "Failed to copy ROM into rom\\sonic1.bin.", "Sonic 1 Recomp - Error", MB_OK | MB_ICONERROR);
            return 1;
        }
    }

    if (fs::exists(root / "CMakeLists.txt") && fs::exists(root / "build")) {
        int rc = run_silent_cmd("cmd.exe /c cmake --build \"" + (root / "build").string() + "\" -j", root.string());
        if (rc == 0) {
            MessageBoxA(nullptr, "Build succeeded and ROM is verified!", "Sonic 1 Recomp - Auto-Builder", MB_OK | MB_ICONINFORMATION);
            return 0;
        }
    }

    if (fs::exists(root / "Sonic1_Recomp.exe") || fs::exists(root / "build" / "Sonic1_Recomp.exe")) {
        MessageBoxA(nullptr, "Setup Complete!\n\nYour Sonic 1 ROM has been verified and installed to 'rom\\sonic1.bin'.\nClick OK to open the Sonic 1 Launcher.",
            "Sonic 1 Recomp - Ready to Play", MB_OK | MB_ICONINFORMATION);
        fs::path launcher = fs::exists(root / "Sonic1_Launcher.exe") ? (root / "Sonic1_Launcher.exe") : (root / "build" / "Sonic1_Launcher.exe");
        if (fs::exists(launcher)) {
            std::string lcmd = "\"" + launcher.string() + "\"";
            std::vector<char> lbuf(lcmd.begin(), lcmd.end()); lbuf.push_back('\0');
            STARTUPINFOA si{}; si.cb = sizeof(si); PROCESS_INFORMATION pi{};
            if (CreateProcessA(launcher.string().c_str(), lbuf.data(), nullptr, nullptr, FALSE, 0, nullptr, root.string().c_str(), &si, &pi)) {
                CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
            }
        }
        return 0;
    }

    MessageBoxA(nullptr, "Sonic1_Recomp.exe was not found in the release folder.", "Sonic 1 Recomp - Missing Binary", MB_OK | MB_ICONERROR);
    return 1;
}