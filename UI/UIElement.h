//
// Created by Yulia Mala on 23.10.2025.
//

#ifndef UIELEMENT_H
#define UIELEMENT_H
#include "../utils/AllEnums.h"

class UIElement {
public:
    virtual ~UIElement() = default;

    int x = 0;
    int y = 0;
    virtual UIType get_type() const = 0;

};
#endif //UIELEMENT_H
