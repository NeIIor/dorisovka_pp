#include "geom_prim.hpp"

#include <math.h>
#include <string.h>

namespace pp {

//----------RECTANGLE-----------------------------------------------------------------------------------------

bool Rectangle::OnMouseDown(const dr4::Event::MouseButton &evt) {
    if (selected_) {
        rect_info_.pos = evt.pos;
        rect_->SetPos(rect_info_.pos);

        resize_dot_->SetCenter(evt.pos);

        return true;
    }

    dr4::Rect2f external_rect = rect_info_;
    external_rect.size = {external_rect.size.x + kBorderThickness, external_rect.size.y + kBorderThickness};

    dr4::Rect2f internal_rect = rect_info_;
    internal_rect.size = {internal_rect.size.x - kBorderThickness, internal_rect.size.y - kBorderThickness};

    if ((external_rect.Contains(evt.pos)) && (!internal_rect.Contains(evt.pos))) {
        cvs_->SetSelectedShape(this);
        selected_ = true;

        resize_dot_->SetCenter(evt.pos);

        return true;
    }

    return false;
}

bool Rectangle::OnMouseUp(const dr4::Event::MouseButton &evt) {
    if (!selected_) {
        return false;
    }

    rect_info_.size = evt.pos - rect_info_.pos;
    if (rect_info_.size.x < 0) {
        if (rect_info_.size.y < 0) {
            rect_info_.pos = rect_info_.pos + rect_info_.size;
        } else {
            rect_info_.pos = {rect_info_.pos.x + rect_info_.size.x, rect_info_.pos.y};
        }
        rect_->SetPos(rect_info_.pos);
    } else {
        if (rect_info_.size.y < 0) {
            rect_info_.pos = {rect_info_.pos.x, rect_info_.pos.y + rect_info_.size.y};
            rect_->SetPos(rect_info_.pos);
        }
    }
    rect_info_.size = {abs(rect_info_.size.x), abs(rect_info_.size.y)};
    rect_->SetSize(rect_info_.size);

    cvs_->SetSelectedShape(NULL);
    selected_ = false;

    return true;
}

bool Rectangle::OnMouseMove(const dr4::Event::MouseMove &evt) {
    if (!selected_) {
        return false;
    }

    rect_info_.size = evt.pos - rect_info_.pos;
    if (rect_info_.size.x < 0) {
        if (rect_info_.size.y < 0) {
            rect_->SetPos(rect_info_.pos + rect_info_.size);
        } else {
            rect_->SetPos({rect_info_.pos.x + rect_info_.size.x, rect_info_.pos.y});
        }
    } else {
        if (rect_info_.size.y < 0) {
            rect_->SetPos({rect_info_.pos.x, rect_info_.pos.y + rect_info_.size.y});
        }
    }
    rect_info_.size = {abs(rect_info_.size.x), abs(rect_info_.size.y)};
    rect_->SetSize(rect_info_.size);

    resize_dot_->SetCenter(evt.pos);

    return true;
}

//----------CIRCLE--------------------------------------------------------------------------------------------

bool Circle::OnMouseDown(const dr4::Event::MouseButton &evt) {
    if (selected_) {
        center_ = evt.pos;
        circle_->SetCenter(evt.pos);
        return true;
    }

    float radius_circle = circle_->GetRadius().x;
    dr4::Vec2f vec = evt.pos - center_;
    float cur_radius = sqrt(vec.x * vec.x + vec.y * vec.y);
    if ((cur_radius > radius_circle - kBorderThickness)
        && (cur_radius < radius_circle + kBorderThickness)) {
        cvs_->SetSelectedShape(this);
        selected_ = true;
        return true;
    }

    return false;
}

bool Circle::OnMouseUp(const dr4::Event::MouseButton &evt) {
    if (!selected_) {
        return false;
    }

    dr4::Vec2f vec = evt.pos - center_;
    float radius = sqrt(vec.x * vec.x + vec.y * vec.y);
    circle_->SetRadius(radius);
    circle_->SetCenter(center_);
    cvs_->SetSelectedShape(NULL);
    selected_ = false;
    return true;
}

bool Circle::OnMouseMove(const dr4::Event::MouseMove &evt) {
    if (!selected_) {
        return false;
    }

    dr4::Vec2f vec = evt.pos - center_;
    float radius = sqrt(vec.x * vec.x + vec.y * vec.y);
    circle_->SetRadius(radius);
    circle_->SetCenter(center_);
    return true;
}

//----------ARROW---------------------------------------------------------------------------------------------

bool Arrow::OnMouseDown(const dr4::Event::MouseButton &evt) {
    if (selected_) {
        start_ = evt.pos;
        line1_->SetStart(evt.pos);
        return true;
    }

    if (IsLineContainPos(line1_, evt.pos)
        || IsLineContainPos(line2_, evt.pos)
        || IsLineContainPos(line3_, evt.pos)) {
        cvs_->SetSelectedShape(this);
        selected_ = true;
        return true;
    }

    return false;
}

bool Arrow::OnMouseUp(const dr4::Event::MouseButton &evt) {
    if (!selected_) {
        return false;
    }

    end_ = evt.pos;
    dr4::Vec2f vec = end_ - start_;
    dr4::Vec2f ortho(-(vec.y), vec.x);
    float len = sqrt(vec.x * vec.x + vec.y * vec.y);
    line1_->SetEnd(end_);

    line2_->SetStart(end_ + (ortho - vec) * kWidthDivSqrt2 / len);
    line2_->SetEnd(end_ - (vec + ortho) * kArrowLen / len);

    line3_->SetStart(end_ + ortho * kWidth / len);
    line3_->SetEnd(end_ - (vec - ortho) * kArrowLen / len);
    cvs_->SetSelectedShape(NULL);
    selected_ = false;
    return true;
}

bool Arrow::OnMouseMove(const dr4::Event::MouseMove &evt) {
    if (!selected_) {
        return false;
    }

    end_ = evt.pos;
    dr4::Vec2f vec = end_ - start_;
    dr4::Vec2f ortho(-(vec.y), vec.x);
    float len = sqrt(vec.x * vec.x + vec.y * vec.y);
    line1_->SetEnd(end_);

    line2_->SetStart(end_ + (ortho - vec) * kWidthDivSqrt2 / len);
    line2_->SetEnd(end_ - (vec + ortho) * kArrowLen / len);

    line3_->SetStart(end_ + ortho * kWidth / len);
    line3_->SetEnd(end_ - (vec - ortho) * kArrowLen / len);
    return true;
}

//----------TEXT----------------------------------------------------------------------------------------------

bool Text::OnMouseDown(const dr4::Event::MouseButton &evt) {
    if (selected_) {
        SetPos(evt.pos);
        return true;
    }

    if (rect_info_.Contains(evt.pos)) {
        cvs_->SetSelectedShape(this);
        selected_ = true;
        return true;
    }

    return false;
}

bool Text::OnMouseUp(const dr4::Event::MouseButton &evt) {
    if (!selected_) {
        return false;
    }

    rect_info_.size = evt.pos - rect_info_.pos;
    if (rect_info_.size.x < 0) {
        if (rect_info_.size.y < 0) {
            texture_->SetPos(rect_info_.pos + rect_info_.size);
            border_->SetPos(rect_info_.pos + rect_info_.size);
        } else {
            texture_->SetPos({rect_info_.pos.x + rect_info_.size.x, rect_info_.pos.y});
            border_->SetPos({rect_info_.pos.x + rect_info_.size.x, rect_info_.pos.y});
        }
    } else {
        if (rect_info_.size.y < 0) {
            texture_->SetPos({rect_info_.pos.x, rect_info_.pos.y + rect_info_.size.y});
            border_->SetPos({rect_info_.pos.x, rect_info_.pos.y + rect_info_.size.y});
        }
    }
    rect_info_.pos = texture_->GetPos();
    rect_info_.size = {abs(rect_info_.size.x), abs(rect_info_.size.y)};
    texture_->SetSize(rect_info_.size);
    border_->SetSize(rect_info_.size);

    selected_ = false;
    printing_ = true;

    return true;
}

bool Text::OnMouseMove(const dr4::Event::MouseMove &evt) {
    if (!selected_) {
        return false;
    }

    rect_info_.size = evt.pos - rect_info_.pos;
    if (rect_info_.size.x < 0) {
        if (rect_info_.size.y < 0) {
            texture_->SetPos(rect_info_.pos + rect_info_.size);
            border_->SetPos(rect_info_.pos + rect_info_.size);
        } else {
            texture_->SetPos({rect_info_.pos.x + rect_info_.size.x, rect_info_.pos.y});
            border_->SetPos({rect_info_.pos.x + rect_info_.size.x, rect_info_.pos.y});
        }
    } else {
        if (rect_info_.size.y < 0) {
            texture_->SetPos({rect_info_.pos.x, rect_info_.pos.y + rect_info_.size.y});
            border_->SetPos({rect_info_.pos.x, rect_info_.pos.y + rect_info_.size.y});
        }
    }
    rect_info_.size = {abs(rect_info_.size.x), abs(rect_info_.size.y)};
    texture_->SetSize(rect_info_.size);
    border_->SetSize(rect_info_.size);

    return true;
}

bool Text::OnKeyDown(const dr4::Event::KeyEvent &evt) {
    if (!printing_) {
        return false;
    }

    auto str = text_->GetText();
    size_t shift = 0;
    switch(evt.sym) {
        case dr4::KeyCode::KEYCODE_ENTER :
            printing_ = false;
            cvs_->SetSelectedShape(NULL);
            return true;
        case dr4::KeyCode::KEYCODE_BACKSPACE :
            if (str.length() > 0) {
                text_->SetText(str.substr(0, str.length() - 1));
                texture_->Clear({0, 0, 0, 0});
                caret_->SetPos(text_->GetPos() + text_->GetBounds());
                caret_pos_--;
            }
            return true;
        default :
            return false;
    }
}

bool Text::OnText(const dr4::Event::TextEvent &evt) {
    if (!printing_) {
        return false;
    }

    if ((strcmp(evt.unicode, "\b") == 0)
        || (strcmp(evt.unicode, "\n") == 0)) {
        return false;
    }

    auto str = text_->GetText();
    text_->SetText(str + evt.unicode);

    caret_pos_++;
    if (text_->GetBounds().x > rect_info_.size.x) {
        text_->SetText(str.substr(0, str.length() - strlen(evt.unicode)) + '\n' + evt.unicode);
        caret_pos_++;
    }
    caret_->SetPos(text_->GetPos() + text_->GetBounds());
    texture_->Clear({0, 0, 0, 0});

    return true;
}

//----------LINE-----------------------------------------------------------------------------------------

bool Line::OnMouseDown(const dr4::Event::MouseButton &evt) {
    if (selected_) {
        start_ = evt.pos;
        line_->SetStart(start_);
        return true;
    }

    dr4::Vec2f line_vec = end_ - start_;
    float line_len = sqrt(line_vec.x * line_vec.x + line_vec.y * line_vec.y);
    
    if (line_len < kEpsilon) {
        return false;
    }
    
    dr4::Vec2f rel_pos = evt.pos - start_;
    float projection = (rel_pos.x * line_vec.x + rel_pos.y * line_vec.y) / (line_len * line_len);
    
    if (projection >= 0 && projection <= 1) {
        dr4::Vec2f closest_point = start_ + line_vec * projection;
        dr4::Vec2f diff = evt.pos - closest_point;
        float distance = sqrt(diff.x * diff.x + diff.y * diff.y);
        
        if (distance <= kBorderThickness * 2) {
            cvs_->SetSelectedShape(this);
            selected_ = true;
            return true;
        }
    }
    
    return false;
}

bool Line::OnMouseUp(const dr4::Event::MouseButton &evt) {
    if (!selected_) {
        return false;
    }

    end_ = evt.pos;
    line_->SetEnd(end_);
    cvs_->SetSelectedShape(NULL);
    selected_ = false;
    return true;
}

bool Line::OnMouseMove(const dr4::Event::MouseMove &evt) {
    if (!selected_) {
        return false;
    }

    end_ = evt.pos;
    line_->SetEnd(end_);
    return true;
}

//----------HEART--------------------------------------------------------------------------------------------

bool Heart::OnMouseDown(const dr4::Event::MouseButton &evt) {
    if (selected_) {
        SetPos(evt.pos);
        return true;
    }

    dr4::Rect2f heart_rect = {
        center_.x - size_.x - 5.0f,
        center_.y - size_.y - 5.0f,
        size_.x * 2 + 10.0f,
        size_.y * 2 + 10.0f
    };
    
    if (heart_rect.Contains(evt.pos)) {
        cvs_->SetSelectedShape(this);
        selected_ = true;
        return true;
    }
    
    return false;
}

bool Heart::OnMouseUp(const dr4::Event::MouseButton &evt) {
    if (!selected_) {
        return false;
    }

    dr4::Vec2f delta = evt.pos - center_;
    size_.x = fabs(delta.x);
    size_.y = fabs(delta.y);
    if (size_.x < 10.0f) size_.x = 10.0f;
    if (size_.y < 10.0f) size_.y = 10.0f;
    
    UpdateHeart();
    cvs_->SetSelectedShape(NULL);
    selected_ = false;
    return true;
}

bool Heart::OnMouseMove(const dr4::Event::MouseMove &evt) {
    if (!selected_) {
        return false;
    }

    dr4::Vec2f delta = evt.pos - center_;
    size_.x = fabs(delta.x);
    size_.y = fabs(delta.y);
    if (size_.x < 10.0f) size_.x = 10.0f;
    if (size_.y < 10.0f) size_.y = 10.0f;
    
    UpdateHeart();
    return true;
}

};