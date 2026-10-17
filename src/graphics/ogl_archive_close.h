#pragma once

enum success : int;

extern "C" __declspec(dllimport) success __fastcall ogl_archive_close_import(void*);
#pragma comment(linker, "/alternatename:__imp_@ogl_archive_close_import@4=__imp_?CloseArchive@Archive@@QAE?AW4success@@XZ")

namespace nr::graphics {
success __fastcall ogl_archive_close_10057d20(void* receiver);
}
