#pragma once

#include <vector>

#include "raygui.h"

// #define IT_SCROLL_ELEMENT_UID_WIDTH 100
// #define IT_SCROLL_ELEMENT_UID_HEIGHT 25
// #define IT_SCROLL_ELEMENT_MUL_WIDTH 40
// #define IT_SCROLL_ELEMENT_MUL_HEIGHT 25
// #define IT_SCROLL_ELEMENT_HEIGHT 70
// #define IT_SCROLL_ELEMENT_MARGIN 10
// #define IT_SCROLL_ELEMENT_DIFF_MODE_MARGIN 15
// #define IT_SCROLL_ELEMENT_REMOVE_BUTTON_WIDTH 25
// #define IT_SCROLL_ELEMENT_REMOVE_BUTTON_MARGIN 10
// #define IT_SCROLL_ELEMENT_ADD_BUTTON_WIDTH 60
// #define IT_SCROLL_ELEMENT_ADD_BUTTON_HEIGHT 25

#define SCROLL_LIST_WIDTH 580
#define SCROLL_LIST_HEIGHT 630

namespace gui
{
    // The first class represents the GUI elements that are used to display
    // the information of the second class objects
    // TODO: do I have to specify that the GuiComp needs a display() method?
    template <class GuiComp, class Obj> class ScrollList : public Component
    {
    private:
        std::vector<GuiComp> gui_components_;
        std::vector<Obj>& objects_;
        Rectangle panel_bounds_;
        Rectangle content_bounds_;
        Vector2 scroll_;
        Rectangle view_;
    public:
        ScrollList(float x, float y);
        std::vector<T>& getItems();
        // void setItFile(ItFile* it_file);
        // void setItFileAndUpdate(ItFile* it_file);
        // void updateItems();
        // void addItem(ItItem& it_item);
        // void removeItem(int index);
        // void addEmptyItem(int index);
        void display() override;
    };
} // namespace gui