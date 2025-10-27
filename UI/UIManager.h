//
// Created by Yulia Mala on 23.10.2025.
//

#ifndef UIMANAGER_H
#define UIMANAGER_H
#include <map>
#include <string>
#include "UIElement.h"


class UIManager {
public:
    UIManager();
    void show(const std::vector<std::string>& names);
    void hide_all();
    const std::vector<UIElement*>& get_visible_elements() const;

private:
    std::unordered_map<std::string, std::unique_ptr<UIElement>> ui_elements;
    std::vector<UIElement*> visible_elements;
};



#endif //UIMANAGER_H
