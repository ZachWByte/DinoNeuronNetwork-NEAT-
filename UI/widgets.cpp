#include "widgets.hpp"
#include <cmath>

namespace WI {


    // === buttons properties ==== //
    bool Button::Update() {
        // hovered the thing:
        if (!enabled) {
            hover = false; 
            held = false;
        }
        hover = CheckCollisionPointRec(GetMousePosition(), rect);
        held = hover && IsMouseButtonDown(MOUSE_BUTTON_LEFT);
        return hover && IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
    }

    void Button::Draw() {
        Color c = held ? Color_Clicked : hover ? Color_Hover : Color_Default;
        
        DrawRectangleRec(rect, c);

        int w = MeasureText(text, fontSize);
        DrawText(text, rect.x + (rect.width - w) / 2, rect.y + (rect.height - fontSize) / 2, fontSize, BLACK);
    
    }

    // slider properties 
    template <typename T>
    T Slider<T>::Locked(T value) {
        if (value < min) return min;
        if (value > max) return max;
        return value;
    }

    template <typename T>
    float Slider<T>::ValueToPosition(T value) {
        if (LogScale) {
            float low = std::log10f(min);
            float high = std::log10f(max);
            // get the percentage of the position
            return (std::log10f(value) - low) / (high - low);
        }
        else return static_cast<float>((value - min)) / static_cast<float>(max - min);
    }

    template <typename T>
    T Slider<T>::PositionToValue(float position) {
        float raw = 0;
        if(LogScale) {
            float low = std::log10f(min);
            float high = std::log10f(max);
            raw = std::pow(10, (low + position * (high - low)));
        }
        else {
            raw = min + position * (max - min);
        }

        // check if its a whole number type:
        if constexpr(std::is_integral_v<T>) return Locked(static_cast<T>(std::round(raw)));
        else return Locked(static_cast<T>(raw));
    }

    template <typename T>
    bool Slider<T>::Update() {
        T old = *value;
        Vector2 mouse = GetMousePosition();

        // bigger hit area than the thin bar so it's easy to grab
        Rectangle hitbox = {rect.x - 12, rect.y - 12, rect.width + 24, rect.height + 24};
        bool hover = CheckCollisionPointRec(mouse, hitbox);

        if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) held = true;
        if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) held = false;

        if (held) {
            float t = (mouse.x - rect.x) / rect.width;
            *value = PositionToValue(t);
        }
        else if (hover) {
            // fine-tune with arrow keys or mouse wheel
            float wheel = GetMouseWheelMove();
            if (IsKeyPressed(KEY_RIGHT)|| IsKeyPressedRepeat(KEY_RIGHT) || wheel > 0)
                *value = Locked(*value + step);
            if (IsKeyPressed(KEY_LEFT) || IsKeyPressedRepeat(KEY_LEFT) || wheel < 0)
                *value = Locked(*value - step);
        }

        return *value != old;
    }

    template <typename T>
    void Slider<T>::Draw() {
        int textY = rect.y - fontSize - 8;

        // label on the left, value on the right, above the bar
        DrawText(text, rect.x, textY, fontSize, Color_Text);
        const char* valueText = std::is_integral_v<T> ? 
            TextFormat("%d", *value) : TextFormat("%.2f", *value);
        int valueW = MeasureText(valueText, fontSize);
        DrawText(valueText, rect.x + rect.width - valueW, textY, fontSize, Color_Text);

        // where the knob goes
        float knobX = rect.x + ValueToPosition(*value) * rect.width;
        float knobY = rect.y + rect.height / 2.0f;

        // bar + filled part
        DrawRectangleRounded(rect, 1.0f, 8, Color_Bar);
        if (knobX - rect.x > 1)
            DrawRectangleRounded({rect.x, rect.y, knobX - rect.x, rect.height}, 1.0f, 8, Color_Fill);

        // knob
        float radius = held ? 13.0f : 10.0f;
        DrawCircleV({knobX, knobY}, radius + 2, WHITE);   // outline
        DrawCircleV({knobX, knobY}, radius, held ? Color_KnobDragged : Color_Knob);
    }

    bool Tickbox::Update() {
        int textW = MeasureText(text, fontSize);
        Rectangle hitbox = {rect.x, rect.y, rect.width + 10 + textW, rect.height};

        hover = CheckCollisionPointRec(GetMousePosition(), hitbox);
        if (hover && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            *value = !*value;
            return true;
        }
        return false;
    }

    void Tickbox::Draw() {
        // box outline (thicker when hovered)
        DrawRectangleLinesEx(rect, hover ? 3 : 2, Color_Box);

        // filled square when ticked
        if (*value) {
            float pad = rect.width * 0.2f;
            DrawRectangleRec({rect.x + pad, rect.y + pad, rect.width - pad * 2, rect.height - pad * 2}, Color_Tick);
        }

        // label to the right, vertically centred
        DrawText(text, rect.x + rect.width + 10, rect.y + (rect.height - fontSize) / 2, fontSize, Color_Text);
    }

    template struct Slider<int>;
    template struct Slider<float>;
}