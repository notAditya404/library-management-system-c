#!/usr/bin/env bash
# Builds the web version into ./site (needs Emscripten)
set -euo pipefail
mkdir -p site
emcc -std=c11 -O2 -Wall -Wextra -Iinclude \
  web/web_api.c src/linked_list.c src/bst.c src/file_operations.c \
  -sMODULARIZE=1 -sEXPORT_NAME=createLibrary -sENVIRONMENT=web,node -sFORCE_FILESYSTEM=1 \
  -sEXPORTED_RUNTIME_METHODS=ccall,FS \
  -sEXPORTED_FUNCTIONS=_lib_init,_lib_save,_lib_add,_lib_delete,_lib_issue,_lib_return,_lib_list,_lib_search \
  -o site/library.js
cp web/index.html site/
