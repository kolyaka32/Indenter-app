/*
 * Copyright (C) 2026, Kazankov Nikolay
 * <nik.kazankov.05@mail.ru>
 */

#include "programMenu.hpp"
#include "../device.hpp"
#include "../../data/cycleTemplate.hpp"


Program ProgramMenu::program{};
unsigned ProgramMenu::autosaveCount = 0;
char* ProgramMenu::saveName = nullptr;
char* ProgramMenu::loadName = nullptr;

ProgramMenu::ProgramMenu(const Window& _window, float _X, float _Y, float _W, float _H)
: Template(_window),
background(_window, _X, _Y, _W, _H, 20.0, 2.0, DARK_GREY),
title(_window, {"Programming", "Программирование"}, {_X, _Y-_H*0.45f, .frame=2, .height=GUI::Info}),
separateRect{(_X-_W/2)*_window.getWidth(), (_Y-_H*0.4f)*_window.getHeight(), _W*_window.getWidth(), 2},
selector(_window, _X-_W/3, _Y+_H*0.05, _W/3, _H*0.9),
newButton(_window,   _X-_W*0.45, _Y-_H*0.45, 0.03, Textures::NewButton),
clearOption(_window, 0.5, 0.5, 0.2, 0.2, {"Clear program?", "Очистить программу?"}, {"Yes", "Да"}, {"No", "Нет"}),
saveButton(_window,  _X-_W*0.37, _Y-_H*0.45, 0.03, Textures::SaveButton),
loadButton(_window,  _X-_W*0.29, _Y-_H*0.45, 0.03, Textures::LoadButton),
startButton(_window, _X+_W*0.37, _Y-_H*0.45, 0.03, Textures::ResumePauseButton),
haltButton(_window,  _X+_W*0.45, _Y-_H*0.45, 0.03, Textures::HaltButton),
netConnectedInfo(_window, {"Not connected", "Не подключён"}, {_X+_W*0.16f, _Y-_H*0.38f, .frame=1}, 1000),
stoppedInfo(_window, {"Program stopped", "Программа остановлена"}, {_X+_W*0.16f, _Y-_H*0.38f, .frame=1}, 1000),
runInfo(_window, {"Program running", "Программа работает"}, {_X+_W*0.16f, _Y-_H*0.38f, .frame=1}, 1000),
fileDialog(_window, "scripts", {"Program file", "Файл программы"}, "prg", "script") {
    // Check autosave count
    if (autosaveCount >= autosaveMaxCount) {
        autosaveCount = autosaveMaxCount - 1;
    }
    // Check, if previous save exist
    SDL_PathInfo info;
    char autosaveFile[100];
    SDL_snprintf(autosaveFile, sizeof(autosaveFile), "scripts\\autosave%d.prg",
        (autosaveCount + autosaveMaxCount - 1) % autosaveMaxCount);
    if (SDL_GetPathInfo(autosaveFile, &info)) {
        program.load(window, autosaveFile);
    } else {
        reset();
    }
}

ProgramMenu::~ProgramMenu() {
    // Save as temporary program for load in next seccion
    autosave();
}

void ProgramMenu::reset() {
    holdingNode = nullptr;
    holdingSubNode = nullptr;
}

void ProgramMenu::autosave() {
    // Get new name
    char autosaveFile[100];
    SDL_snprintf(autosaveFile, sizeof(autosaveFile), "scripts\\autosave%d.prg", autosaveCount);
    program.save(autosaveFile);
    // Update counter
    autosaveCount = (autosaveCount + 1) % autosaveMaxCount;
}

bool ProgramMenu::click(const Mouse _mouse) {
    // Check on stop interaction
    selector.checkOff(_mouse);
    program.checkOff(_mouse);
    // Check option box
    if (GUI::Code code = clearOption.click(_mouse)) {
        if (code == GUI::Button1) {
            // Additional save before clearing
            autosave();
            // Clear program
            program.reset(window);
            clearOption.close();
        } else if (code == GUI::Button2) {
            // Close this menu
            clearOption.close();
        }
        return true;
    }
    // Check on buttons press
    if (newButton.in(_mouse)) {
        if (program.isExecuting()) {
            runInfo.reset();
        } else {
            clearOption.open();
        }
        return true;
    }
    if (saveButton.in(_mouse)) {
        fileDialog.showSave(save);
        return true;
    }
    if (loadButton.in(_mouse)) {
        if (program.isExecuting()) {
            runInfo.reset();
        } else {
            fileDialog.showOpen(load);
        }
        return true;
    }
    if (startButton.in(_mouse)) {
        if (device.isConnected()) {
            program.start();
        } else {
            netConnectedInfo.reset();
        }
        return true;
    }
    if (haltButton.in(_mouse)) {
        program.stop();
        // Additional stop movement
        device.sendStop();
        return true;
    }
    if (!program.isExecuting()) {
        // Check, if start movement of node
        switch (program.click(_mouse, &holdingNode)) {
        case GUI::Some:
            lastPos = _mouse.getPos();
            logger.additional("Start holding");
            return true;
    
        case GUI::Activate:
            holdingSubNode = holdingNode->takeSubNode();
            holdingNode = nullptr;
            lastPos = _mouse.getPos();
            logger.additional("Start holding subnode");
            return true;
        
        default:
            break;
        }
        // Check, if create new node
        holdingNode = selector.click(_mouse);
        if (holdingNode) {
            program.add(holdingNode);
            lastPos = _mouse.getPos();
            return true;
        }
    }
    return false;
}

void ProgramMenu::unclick(const Mouse _mouse) {
    if (holdingNode) {
        // Check, if delete node
        if (selector.in(_mouse)) {
            program.deleteNode(holdingNode);
            holdingNode = nullptr;
            logger.additional("Removed node");
            return;
        }
        // Try link holding node (first) to previous node
        if (program.tryConnectTop(holdingNode)) {
            holdingNode = nullptr;
            logger.additional("Connect node top");
            return;
        }
        // Try link last node to others
        if (program.tryConnectBottom(holdingNode)) {
            holdingNode = nullptr;
            logger.additional("Connect node bottom");
            return;
        }
        holdingNode = nullptr; 
    }
    if (holdingSubNode) {
        // Check, if could add subnode
        if (!program.tryConnectSubNode(holdingSubNode)) {
            // Delete this node if unconnected
            delete holdingSubNode;
        }
        holdingSubNode = nullptr;
        return;
    }
    // Check on unclicking on nodes
    selector.unclick();
    program.unclick();
}

bool ProgramMenu::type(SDL_Keycode _code) {
    if (!program.isExecuting()) {
        if (selector.type(_code)) {
            return true;
        }
        if (program.type(_code)) {
            return true;
        }
    }
    return false;
}

bool ProgramMenu::writeString(const char* _str) {
    if (!program.isExecuting()) {
        if (selector.writeString(_str)) {
            return true;
        }
        if (program.writeString(_str)) {
            return true;
        }
    }
    return false;
}

void ProgramMenu::update(const Mouse _mouse) {
    // Update info boxes
    netConnectedInfo.update();
    stoppedInfo.update();
    runInfo.update();
    selector.update(_mouse);

    // Check for movement of node
    if (holdingNode) {
        // Get relative movement
        float dx = (_mouse.getX() - lastPos.x) / window.getWidth();
        float dy = (_mouse.getY() - lastPos.y) / window.getHeight();
        // Move this and connected nodes in reverse order
        Node* moveNode = holdingNode;
        while (moveNode) {
            moveNode->move(dx, dy);
            moveNode = moveNode->getNext();
        }
        // Update position
        lastPos = _mouse.getPos();
    }
    if (holdingSubNode) {
        // Get relative movement
        float dx = (_mouse.getX() - lastPos.x) / window.getWidth();
        float dy = (_mouse.getY() - lastPos.y) / window.getHeight();
        holdingSubNode->move(dx, dy);
        // Update position
        lastPos = _mouse.getPos();
    }

    program.update(_mouse);

    if (program.isStopped()) {
        // Show message
        stoppedInfo.reset();
    }
    // Check on save
    if (saveName) {
        program.save(saveName);
        SDL_free(saveName);
        saveName = nullptr;
    }
    // Check on load
    if (loadName) {
        program.load(window, loadName);
        SDL_free(loadName);
        loadName = nullptr;
    }
}

void ProgramMenu::blit() const {
    background.blit();
    title.blit();
    window.setDrawColor(BLACK);
    window.drawRect(separateRect);
    selector.blit();
    newButton.blit();
    saveButton.blit();
    loadButton.blit();
    startButton.blit();
    haltButton.blit();
    netConnectedInfo.blit();
    
    program.blit();
    if (holdingSubNode) {
        holdingSubNode->blit();
    }

    // Top
    stoppedInfo.blit();
    runInfo.blit();
    clearOption.blit();

}

void ProgramMenu::save(void* _userdata, const char* const* _filelist, int _filter) {
    // Check, if all avaliable
    if (_filelist == nullptr || _filter < 0) {
        return;
    }
    // ! Move to fileDialog
    // Select name
    const char* file = *_filelist;
    size_t len = SDL_strlen(file);
    // Finding dot for type
    for (int i=len; i > 0; --i) {
        if (file[i] == '.') {
            SDL_asprintf(&saveName, "%*s.prg", i, file);
            return;
        }
        if (file[i] == '\\' || file[i] == '/') {
            break;
        }
    }
    // If not find - adding
    SDL_asprintf(&saveName, "%s.prg", file);
}

void ProgramMenu::load(void* _userdata, const char* const* _filelist, int _filter) {
    // Check, if all avaliable
    if (_filelist == nullptr || _filter < 0) {
        return;
    }
    // Write getted name
    SDL_asprintf(&loadName, "%s", *_filelist);
}
