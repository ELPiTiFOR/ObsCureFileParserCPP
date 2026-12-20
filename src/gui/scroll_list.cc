#include "scroll_list.hh"

#include "gui/scissors.hh"
#include "utils/utils.hh"

namespace gui
{
    ItScrollList::ItScrollList(float x, float y)
        : Component(x, y,
            IT_SCROLL_LIST_WIDTH,
            IT_SCROLL_LIST_HEIGHT
        )
        , panel_bounds_((Rectangle){ x, y,
            IT_SCROLL_LIST_WIDTH,
            IT_SCROLL_LIST_HEIGHT }
        )
        , content_bounds_((Rectangle{ 0, 0,
            IT_SCROLL_LIST_WIDTH - 20,
            0 })
        )
        , scroll_({0, 0})
        , view_({0, 0})
        , it_file_(nullptr)
    {}

    std::vector<ItScrollElement>& ItScrollList::getItems()
    {
        return items_;
    }

    ItFile* ItScrollList::getItFile()
    {
        return it_file_;
    }

    void ItScrollList::setItFile(ItFile* it_file)
    {
        it_file_ = it_file;
    }

    void ItScrollList::setItFileAndUpdate(ItFile* it_file)
    {
        if (it_file == it_file_)
        {
            return;
        }

        setItFile(it_file);
        if (!it_file_)
        {
            return;
        }

        items_.clear();
        updateItems();
    }

    void ItScrollList::updateItems()
    {
        if (!it_file_)
        {
            return;
        }

        int index = 0;
        for (ItItem& it_item : it_file_->getItems())
        {
            addItem(it_item);
            items_.back().getRemoveButton().setPressedCallback([this, index]() {
                this->removeItem(index);
            });
            items_.back().getAddUpButton().setPressedCallback([this, index]() {
                this->addEmptyItem(index);
            });
            items_.back().getAddDownButton().setPressedCallback([this, index]() {
                this->addEmptyItem(index + 1);
            });
            ++index;
        }
    }

    void ItScrollList::addItem(ItItem& it_item)
    {
        items_.push_back(ItScrollElement(it_item));
    }

    void ItScrollList::removeItem(int index)
    {
        if (!it_file_)
        {
            return;
        }

        int i = 0;
        std::vector<ItItem>& items = it_file_->getItems();
        for (std::vector<ItItem>::iterator it = items.begin();
            it != items.end(); ++it)
        {
            if (i == index)
            {
                items.erase(it);
                break;
            }

            ++i;
        }

        items_.clear();
        updateItems();
    }

    void ItScrollList::addEmptyItem(int index)
    {
        if (!it_file_)
        {
            return;
        }

        std::vector<ItItem>& items = it_file_->getItems();
        if (index == items.size())
        {
            // handle push_back() case
            items.push_back(ItItem(
                oci::weak_flashlight.type, 0x0, oci::no_document_id.id, 0,
                oci::DiffMode(0x7)
            ));
            items_.clear();
            updateItems();
            return;
        }

        int i = 0;
        for (std::vector<ItItem>::iterator it = items.begin();
            it != items.end(); ++it)
        {
            if (i == index)
            {
                items.insert(it, ItItem(
                    oci::weak_flashlight.type, 0x0, oci::no_document_id.id, 0,
                    oci::DiffMode(0x7)
                ));
                break;
            }

            ++i;
        }

        items_.clear();
        updateItems();
    }

    void ItScrollList::display()
    {
        content_bounds_.x = x_;
        content_bounds_.y = y_;
        float element_height = 0;
        if (!items_.empty())
        {
            element_height = items_.back().getHeight();
        }

        // TODO: increase height only if necessary
        // we add some more height at the end so that the last Dropdowns can fit
        // TODO: when the dropdown is closed, do not move the view, reduce
        // the height little by little
        float new_height = items_.size() * element_height;
        if (items_.size() /*&& items_.back().getItemTypeSelector().getDropdown().getIsOpen()*/)
        {
            new_height += oci::all_items.size() * 27;
        }
        else if (items_.size() /*&& items_.back().getExtraInfoSelector().getDropdown().getIsOpen()*/)
        {
            new_height += oci::all_extra_infos.size() * 27;
        }
        content_bounds_.height = new_height;
        panel_bounds_.x = x_;
        panel_bounds_.y = y_;

        GuiScrollPanel(panel_bounds_, nullptr, content_bounds_, &scroll_, &view_);
        Scissors::StartScissors(view_);

        for (int i = items_.size() - 1; i >= 0; i--) 
        {
            float start_y = view_.y + scroll_.y + (i * element_height)
                + IT_SCROLL_ELEMENT_MARGIN;
            float start_x = view_.x + scroll_.x + IT_SCROLL_ELEMENT_MARGIN;

            ItScrollElement& element = items_.at(i);
            if (start_y + element_height < view_.y || start_y > view_.y + view_.height)
            {
                // only display the dropdown
                element.setX(start_x);
                element.setY(start_y);
                element.displayItemTypeSelector();
                element.displayExtraInfoSelector();
                continue;
            }

            GuiLine((Rectangle){ start_x , start_y + element_height
                - IT_SCROLL_ELEMENT_MARGIN, IT_SCROLL_LIST_WIDTH - IT_SCROLL_ELEMENT_MARGIN, 1 }, NULL);

            element.setX(start_x);
            element.setY(start_y);
            element.display();
        }

        Scissors::EndScissors();
    }
}