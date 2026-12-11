#pragma once
#include "raylib.h"
#include <type_traits>

namespace WI {
    struct Button {
        Rectangle rect;
        const char* text;
        int fontSize = 24;

        bool hover = false;
        bool held = false;
        bool enabled = false; // eg when it is out of frame or soemthing

        // here are some other colour settings you can choose from:
        Color Color_Default;
        Color Color_Hover;
        Color Color_Clicked;

        // return true if clicked
        bool Update();
        void Draw();
        Button(Rectangle Size, char* Text, Color COLOUR_DEFAULT, Color COLOUR_HOVER, Color COLOUR_CLICKED,
             int FontSize = 24) : rect(Size), text(Text), 
             Color_Default(COLOUR_DEFAULT), Color_Hover(COLOUR_HOVER), Color_Clicked(COLOUR_CLICKED),
             fontSize(FontSize) {};
    };

    template <typename T>
    struct Slider {
        Rectangle rect;
        const char* text;
        
        // values:
        T* value;
        T min, max;

        // color settings:
        Color Color_Bar;
        Color Color_Fill;
        Color Color_Knob;
        Color Color_KnobDragged;
        Color Color_Text;

        bool LogScale = false;
        T step = 1;
        int fontSize = 24;
    
        // this is if you are holding onto the slider
        bool held = false; 

        bool Update();
        void Draw();
        T Locked(T value); // this ensures that the value get stucked within a certain value

        // this is to obtain the value of the position
        float ValueToPosition(T value);
        T PositionToValue(float position);

         Slider(Rectangle Size, const char* Text, T* Value, T Min, T Max,
           Color COLOUR_BAR, Color COLOUR_FILL, Color COLOUR_KNOB, Color COLOUR_KNOB_DRAGGED,
           Color COLOUR_TEXT = BLACK, bool LOG_SCALE = false, T Step = 1, int FontSize = 24)
        : rect(Size), text(Text), value(Value), min(Min), max(Max),
          Color_Bar(COLOUR_BAR), Color_Fill(COLOUR_FILL),
          Color_Knob(COLOUR_KNOB), Color_KnobDragged(COLOUR_KNOB_DRAGGED),
          Color_Text(COLOUR_TEXT),
          LogScale(LOG_SCALE), step(Step <= 0 ? T(1) : Step), fontSize(FontSize)
        {
            if (LogScale && min < 1) min = 1;   
            if (max <= min) max = min + 1;       
            if (*value < min) *value = min;    
            if (*value > max) *value = max;
        }
    };

    struct Tickbox {
        Rectangle rect;          
        const char* text;
        bool* value;             

        Color Color_Box;
        Color Color_Tick;
        Color Color_Text;
        int fontSize = 20;

        bool hover = false;

        bool Update();           // returns true when it was clicked (value changed)
        void Draw();

        Tickbox(Rectangle Size, const char* Text, bool* Value,
                Color COLOUR_BOX = DARKGRAY, Color COLOUR_TICK = BLUE, Color COLOUR_TEXT = BLACK,
                int FontSize = 20)
            : rect(Size), text(Text), value(Value),
            Color_Box(COLOUR_BOX), Color_Tick(COLOUR_TICK), Color_Text(COLOUR_TEXT),
            fontSize(FontSize) {}
    };
}