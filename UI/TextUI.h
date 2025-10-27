//
// Created by Yulia Mala on 23.10.2025.
//

#ifndef TEXTUI_H
#define TEXTUI_H
#include <string>

#include "UIElement.h"
#include "UIManager.h"


class TextUI: public UIElement{
public:
    std::string text;
    int size = 24;
};



#endif //TEXTUI_H
