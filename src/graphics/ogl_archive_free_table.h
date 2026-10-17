#pragma once

extern "C" __declspec(dllimport) void __fastcall ogl_archive_free_table_import(void*);
#pragma comment(linker, "/alternatename:__imp_@ogl_archive_free_table_import@4=__imp_?freeTable@ArchiveHashTable@@QAEXXZ")

namespace nr::graphics {
void __fastcall ogl_archive_free_table_10057d1a(void* receiver);
}
