/*
 * Copyright (C) 2026, Kazankov Nikolay
 * <nik.kazankov.05@mail.ru>
 */

#pragma once

#include "node.hpp"


// Node for wait time
class WaitTime : public Node {
private:
    timer exceedTime;

    GUI::StaticText text;
    GUI::TypeBox timeTyper;

public:
    WaitTime(const Window& window, float X, float Y, const char* force = "10");

    // Programming
    Node* copy() override;
    void move(float X, float Y) override;
    void checkOff(const Mouse mouse) override;
    GUI::Code click(const Mouse mouse) override;
    void unclick() override;
    bool type(SDL_Keycode code) override;
    bool writeString(const char* str) override;
    void update(float mouseX) override;
    void blit() const override;

    // Execution
    void reset() override;
    Node* use() override;
    Node* handleUpdate() override;
    void save(SDL_IOStream* ofstream) override;
};
