#include "inventory_element.hh"

namespace gui
{
    InventoryElement::InventoryElement(SavInventoryElement& element)
        : Component(
            0, 0,
            INVENTORY_ELEMENT_QUAN_WIDTH, INVENTORY_ELEMENT_QUAN_HEIGHT
        )
        , sav_inventory_element_(element)
        , quantity_ammo(gui::TextBox(
            0, 0,
            INVENTORY_ELEMENT_QUAN_WIDTH,
            INVENTORY_ELEMENT_QUAN_HEIGHT
        ))
    {}

    void InventoryElement::display()
    {
        if (sav_inventory_element_.type == InventoryElementType::ITEM)
        {
            // display item
            return;
        }

        // display ammo
        quantity_ammo.setX(x_);
        quantity_ammo.setY(y_);
        quantity_ammo.display();
    }
}