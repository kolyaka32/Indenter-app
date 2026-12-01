/*
 * Copyright (C) 2026, Kazankov Nikolay
 * <nik.kazankov.05@mail.ru>
 */

#include "waitTime.hpp"


WaitTime::WaitTime(const Window& _window, float _X, float _Y, const char* _text)
: Node(_window, _X, _Y, Textures::BlockLongWait),
exceedTime(0),
text(_window, {"Wait                sec", "Ждать               сек"}, {_X-rect.w/2/window.getWidth()+0.005f, _Y, .horAli=GUI::Left}),
timeTyper(_window, {_X + (LanguagedText::getLanguage()==Language::Russian ? -0.019f : -0.028f),
    _Y-0.002f, .height=GUI::Medium, .horAli=GUI::Left, .textColor=BLACK, .backColor=WHITE}, 6, _text) {}

Node* WaitTime::copy() {
    return new WaitTime{window, (rect.x+rect.w/2)/window.getWidth(),
        (rect.y+rect.h/2)/window.getHeight(), timeTyper.getString()};
}

void WaitTime::move(float _X, float _Y) {
    Node::move(_X, _Y);
    text.move(_X, _Y);
    timeTyper.move(_X, _Y);
}

void WaitTime::checkOff(const Mouse _mouse) {
    timeTyper.checkOff(_mouse);
}

GUI::Code WaitTime::click(const Mouse _mouse) {
    if (in(_mouse)){
        if (timeTyper.click(_mouse)) {
            return GUI::Button1;
        }
        disconnectPrevious();
        return GUI::Some;
    }
    return GUI::None;
}

void WaitTime::unclick() {
    timeTyper.unclick();
}

bool WaitTime::type(SDL_Keycode _code) {
    return timeTyper.type(_code);
}

bool WaitTime::writeString(const char* _str) {
    return timeTyper.writeString(_str);
}

void WaitTime::update(float _mouseX) {
    timeTyper.update(_mouseX);
}

void WaitTime::blit() const {
    Node::blit();
    text.blit();
    timeTyper.blit();
}

void WaitTime::reset() {
    // Set as maximal value (never)
    exceedTime = SDL_MAX_UINT64;
}

Node* WaitTime::use() {
    float time = SDL_atof(timeTyper.getString());
    exceedTime = getTime() + time*1000.0f;
    logger.additional("> Start waiting: %f", time);
    return this;
}

Node* WaitTime::handleUpdate() {
    if (getTime() > exceedTime) {
        return nextNode;
    }
    return (Node*)this;
}

void WaitTime::save(SDL_IOStream* _fout) {
    saveMain(_fout, NodeType::WaitTime);
    SDL_IOprintf(_fout, " %s", timeTyper.getString());
}
