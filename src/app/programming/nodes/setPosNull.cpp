/*
 * Copyright (C) 2026, Kazankov Nikolay
 * <nik.kazankov.05@mail.ru>
 */

#include "setPosNull.hpp"
#include "../../output/collectedData.hpp"


SetPosNullNode::SetPosNullNode(const Window& _window, float _X, float _Y)
: Node(_window, _X, _Y, Textures::BlockLongAction),
text(_window, {"Set position null", "Обнулить позицию"}, {_X-rect.w/2/window.getWidth()+0.005f, _Y, .horAli=GUI::Left}) {}

Node* SetPosNullNode::copy() {
    return new SetPosNullNode{window, (rect.x+rect.w/2)/window.getWidth(),
        (rect.y+rect.h/2)/window.getHeight()};
}

void SetPosNullNode::move(float _X, float _Y) {
    Node::move(_X, _Y);
    text.move(_X, _Y);
}

void SetPosNullNode::blit() const {
    Node::blit();
    text.blit();
}

Node* SetPosNullNode::use() {
    collectedData.setForceNullAsAvar();
    logger.additional("> Set graph pos null");
    return nextNode;
}

void SetPosNullNode::save(SDL_IOStream* _fout) {
    saveMain(_fout, NodeType::SetForceNull);
}
