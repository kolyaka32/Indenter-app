/*
 * Copyright (C) 2026, Kazankov Nikolay
 * <nik.kazankov.05@mail.ru>
 */

#pragma once

#include "node.hpp"


// Node for set force graph null
class SetPosNullNode : public Node {
private:
    GUI::StaticText text;

public:
    SetPosNullNode(const Window &window, float X, float Y);

    // Programming
    Node* copy() override;
    void move(float X, float Y) override;
    void blit() const override;

    // Execution
    Node* use() override;
    void save(SDL_IOStream* ofstream) override;
};
