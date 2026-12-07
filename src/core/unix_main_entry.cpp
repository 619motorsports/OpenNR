#ifndef _WIN32

extern "C" void nr_win32_set_command_line(int argc, char** argv);

#if defined(NR2003_UNIX_ENTRY_SERVER)
namespace nr2003::server {
void crt_process_entry_006c6110();
}
int main(int argc, char** argv) {
    nr_win32_set_command_line(argc, argv);
    nr2003::server::crt_process_entry_006c6110();
    return 0;
}
#else
namespace nr2003::core {
void crt_process_entry_006c6600();
}
int main(int argc, char** argv) {
    nr_win32_set_command_line(argc, argv);
    nr2003::core::crt_process_entry_006c6600();
    return 0;
}
#endif

#endif // !_WIN32
