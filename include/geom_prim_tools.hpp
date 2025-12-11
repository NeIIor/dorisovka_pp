#ifndef GEOM_PRIM_TOOLS_HPP
#define GEOM_PRIM_TOOLS_HPP

#include "pp/tool.hpp"
#include "pp/canvas.hpp"

#include "geom_prim.hpp"

namespace pp {

class RectangleTool : public pp::Tool {
    private:
        pp::Canvas* cvs_;

        bool is_drawing_;

        Rectangle* rect_;

        const std::string kIcon = "1";
        const std::string kName = "RectangleTool";

    public:
        RectangleTool(pp::Canvas* cvs)
            :cvs_(cvs), is_drawing_(false), rect_(NULL) {};

        virtual std::string_view Icon() const override {return kIcon;};
        virtual std::string_view Name() const override {return kName;};
        virtual bool IsCurrentlyDrawing() const override {return is_drawing_;};

        virtual void OnStart() override {
            is_drawing_ = false;
            rect_ = new Rectangle(cvs_->GetWindow()->CreateRectangle(), cvs_);
            rect_->SetTheme(cvs_->GetControlsTheme());
            cvs_->AddShape(rect_);
            cvs_->SetSelectedShape(rect_);
        };
        virtual void OnBreak() override {
            if (!is_drawing_) {
                return;
            }
            cvs_->DelShape(rect_);
            OnEnd();
        };
        virtual void OnEnd() override {
            rect_ = NULL;
            is_drawing_ = false;
            cvs_->SetSelectedShape(NULL);
        };

        virtual bool OnMouseDown(const dr4::Event::MouseButton &evt) override;
        virtual bool OnMouseUp(const dr4::Event::MouseButton &evt) override;
        virtual bool OnMouseMove(const dr4::Event::MouseMove &evt) override;
};

class CircleTool : public pp::Tool {
    private:
        pp::Canvas* cvs_;

        bool is_drawing_;

        Circle* circle_;

        const std::string kIcon = "2";
        const std::string kName = "CircleTool";

    public:
        CircleTool(pp::Canvas* cvs)
            :cvs_(cvs), is_drawing_(false), circle_(NULL) {};

        virtual std::string_view Icon() const override {return kIcon;};
        virtual std::string_view Name() const override {return kName;};
        virtual bool IsCurrentlyDrawing() const override {return is_drawing_;};

        virtual void OnStart() override {
            is_drawing_ = false;
            circle_ = new Circle(cvs_->GetWindow()->CreateCircle(), cvs_);
            circle_->SetTheme(cvs_->GetControlsTheme());
            cvs_->AddShape(circle_);
            cvs_->SetSelectedShape(circle_);
        };
        virtual void OnBreak() override {
            if (!is_drawing_) {
                return;
            }
            cvs_->DelShape(circle_);
            OnEnd();
        };
        virtual void OnEnd() override {
            circle_ = NULL;
            is_drawing_ = false;
            cvs_->SetSelectedShape(NULL);
        };

        virtual bool OnMouseDown(const dr4::Event::MouseButton &evt) override;
        virtual bool OnMouseUp(const dr4::Event::MouseButton &evt) override;
        virtual bool OnMouseMove(const dr4::Event::MouseMove &evt) override;
};

class ArrowTool : public pp::Tool {
    private:
        pp::Canvas* cvs_;

        bool is_drawing_;

        Arrow* arrow_;

        const std::string kIcon = "3";
        const std::string kName = "ArrowTool";

    public:
        ArrowTool(pp::Canvas* cvs)
            :cvs_(cvs), is_drawing_(false), arrow_(NULL) {};

        virtual std::string_view Icon() const override {return kIcon;};
        virtual std::string_view Name() const override {return kName;};
        virtual bool IsCurrentlyDrawing() const override {return is_drawing_;};

        virtual void OnStart() override {
            is_drawing_ = false;
            arrow_ = new Arrow(cvs_->GetWindow()->CreateLine(),
                               cvs_->GetWindow()->CreateLine(),
                               cvs_->GetWindow()->CreateLine(), cvs_);
            arrow_->SetTheme(cvs_->GetControlsTheme());
            cvs_->AddShape(arrow_);
            cvs_->SetSelectedShape(arrow_);
        };
        virtual void OnBreak() override {
            if (!is_drawing_) {
                return;
            }
            cvs_->DelShape(arrow_);
            OnEnd();
        };
        virtual void OnEnd() override {
            arrow_ = NULL;
            is_drawing_ = false;
            cvs_->SetSelectedShape(NULL);
        };

        virtual bool OnMouseDown(const dr4::Event::MouseButton &evt) override;
        virtual bool OnMouseUp(const dr4::Event::MouseButton &evt) override;
        virtual bool OnMouseMove(const dr4::Event::MouseMove &evt) override;
};

class TextTool : public pp::Tool {
    private:
        pp::Canvas* cvs_;

        bool is_drawing_;
        bool is_printing_;

        Text* text_;

        const std::string kIcon = "5";
        const std::string kName = "TextTool";

    public:
        TextTool(pp::Canvas* cvs)
            :cvs_(cvs), is_drawing_(false), text_(NULL) {};

        virtual std::string_view Icon() const override {return kIcon;};
        virtual std::string_view Name() const override {return kName;};
        virtual bool IsCurrentlyDrawing() const override {return is_drawing_;};

        virtual void OnStart() override {
            is_drawing_ = false;
            is_printing_ = false;
            text_ = new Text(cvs_);
            text_->SetTheme(cvs_->GetControlsTheme());
            cvs_->AddShape(text_);
            cvs_->SetSelectedShape(text_);
        };
        virtual void OnBreak() override {
            if (!is_drawing_) {
                return;
            }
            cvs_->DelShape(text_);
            OnEnd();
        };
        virtual void OnEnd() override {
            text_ = NULL;
            is_drawing_ = false;
            cvs_->SetSelectedShape(NULL);
        };

        virtual bool OnMouseDown(const dr4::Event::MouseButton &evt) override;
        virtual bool OnMouseUp(const dr4::Event::MouseButton &evt) override;
        virtual bool OnMouseMove(const dr4::Event::MouseMove &evt) override;
        virtual bool OnKeyDown(const dr4::Event::KeyEvent &) override;
        virtual bool OnText(const dr4::Event::TextEvent &) override;
        virtual bool OnIdle(const IdleEvent &) override;
};

class LineTool : public pp::Tool {
    private:
        pp::Canvas* cvs_;
        bool is_drawing_;
        Line* line_;

        const std::string kIcon = "4";
        const std::string kName = "LineTool";

    public:
        LineTool(pp::Canvas* cvs)
            :cvs_(cvs), is_drawing_(false), line_(NULL) {};

        virtual std::string_view Icon() const override {return kIcon;};
        virtual std::string_view Name() const override {return kName;};
        virtual bool IsCurrentlyDrawing() const override {return is_drawing_;};

        virtual void OnStart() override {
            is_drawing_ = false;
            line_ = new Line(cvs_->GetWindow()->CreateLine(), cvs_);
            line_->SetTheme(cvs_->GetControlsTheme());
            cvs_->AddShape(line_);
            cvs_->SetSelectedShape(line_);
        };
        virtual void OnBreak() override {
            if (!is_drawing_) {
                return;
            }
            cvs_->DelShape(line_);
            OnEnd();
        };
        virtual void OnEnd() override {
            line_ = NULL;
            is_drawing_ = false;
            cvs_->SetSelectedShape(NULL);
        };

        virtual bool OnMouseDown(const dr4::Event::MouseButton &evt) override;
        virtual bool OnMouseUp(const dr4::Event::MouseButton &evt) override;
        virtual bool OnMouseMove(const dr4::Event::MouseMove &evt) override;
};

class HeartTool : public Tool {
    private:
        Canvas* cvs_;

        bool is_drawing_;

        Heart* heart_;

        const std::string kIcon = "6";
        const std::string kName = "HeartTool";

    public:
        HeartTool(Canvas* cvs)
            :cvs_(cvs), is_drawing_(false), heart_(NULL) {};

        virtual std::string_view Icon() const override {return kIcon;};
        virtual std::string_view Name() const override {return kName;};
        virtual bool IsCurrentlyDrawing() const override {return is_drawing_;};

        virtual void OnStart() override {
            is_drawing_ = false;
            heart_ = new Heart(cvs_);
            heart_->SetTheme(cvs_->GetControlsTheme());
            cvs_->AddShape(heart_);
            cvs_->SetSelectedShape(heart_);
        };
        virtual void OnBreak() override {
            if (!is_drawing_) {
                return;
            }
            cvs_->DelShape(heart_);
            OnEnd();
        };
        virtual void OnEnd() override {
            heart_ = NULL;
            is_drawing_ = false;
            cvs_->SetSelectedShape(NULL);
        };

        virtual bool OnMouseDown(const dr4::Event::MouseButton &evt) override;
        virtual bool OnMouseUp(const dr4::Event::MouseButton &evt) override;
        virtual bool OnMouseMove(const dr4::Event::MouseMove &evt) override;
};

};

#endif // GEOM_PRIM_TOOLS_HPP