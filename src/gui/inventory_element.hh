#pragma once

#include "gui/component.hh"
#include "gui/text_box.hh"
#include "sav/sav_file.hh"

#define INVENTORY_ELEMENT_QUAN_WIDTH 40
#define INVENTORY_ELEMENT_QUAN_HEIGHT 25

namespace gui
{
    class InventoryElement : public Component
    {
    public:
        InventoryElement(SavInventoryElement& element);
        void display();
    private:
        SavInventoryElement& sav_inventory_element_;
        gui::TextBox quantity_ammo;
    };
}