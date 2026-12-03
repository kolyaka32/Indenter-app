/*
 * Copyright (C) 2026, Kazankov Nikolay
 * <nik.kazankov.05@mail.ru>
 */

#include "fileDialog.hpp"


FileDialog::DialogData FileDialog::data{};

FileDialog::FileDialog(const Window& _window, const char* _folder, const LanguagedText&& _filter, const char* _pattern,
    const char* _baseName)
: window(_window.window),
filter{nullptr, _pattern} {
    SDL_CreateDirectory(_folder);
    SDL_snprintf(filterText, sizeof(filterText), "%s", _filter.getString().c_str());
    filter.name = filterText;
    char* directory = SDL_GetCurrentDirectory();
    SDL_snprintf(saveLocation, sizeof(saveLocation), "%s%s\\%s.%s", directory, _folder, _baseName, _pattern);
    SDL_free(directory);
}

void FileDialog::showSave(char** _saveName) const {
    data = {_saveName, filter.pattern};
    SDL_ShowSaveFileDialog(dialog, nullptr, window, &filter, 1, saveLocation);
}

void FileDialog::showOpen(char** _loadName) const {
    data = {_loadName, filter.pattern};
    SDL_ShowOpenFileDialog(dialog, nullptr, window, &filter, 1, saveLocation, false);
}

void SDLCALL FileDialog::dialog(void* _data, const char* const* _filelist, int _filter) {
    // Check, if all avaliable
    if (_filelist == nullptr || _filter < 0) {
        return;
    }
    // Select name
    const char* file = *_filelist;
    size_t len = SDL_strlen(file) - SDL_strlen(data.pattern);
    // Compare to pattern
    if (SDL_strcmp(file+len, data.pattern)) {
        // Not valid name - adding
        SDL_asprintf(data.saveName, "%s.prg", file);
        return;
    }
    // Valid name
    SDL_asprintf(data.saveName, "%s", file);
}
