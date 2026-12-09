#pragma once
#include "raylib.h"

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

    struct Slider {
        Rectangle rect;
        const char* text;
        
        // values:
        int* value;
        int min;
        int max;

        // color settings:
        Color Color_Bar;
        Color Color_Fill;
        Color Color_Knob;
        Color Color_KnobDragged;
        Color Color_Text;

        bool LogScale = false;
        int step = 1;
        int fontSize = 24;
    
        // this is if you are holding onto the slider
        bool held = false; 

        bool Update();
        void Draw();
        int Locked(int value); // this ensures that the value get stucked within a certain value

        // this is to obtain the value of the position
        float ValueToPosition(int value);
        float PositionToValue(float position);

         Slider(Rectangle Size, const char* Text, int* Value, int Min, int Max,
           Color COLOUR_BAR, Color COLOUR_FILL, Color COLOUR_KNOB, Color COLOUR_KNOB_DRAGGED,
           Color COLOUR_TEXT = BLACK, bool LOG_SCALE = false, int Step = 1, int FontSize = 24)
        : rect(Size), text(Text), value(Value), min(Min), max(Max),
          Color_Bar(COLOUR_BAR), Color_Fill(COLOUR_FILL),
          Color_Knob(COLOUR_KNOB), Color_KnobDragged(COLOUR_KNOB_DRAGGED),
          Color_Text(COLOUR_TEXT),
          LogScale(LOG_SCALE), step(Step < 1 ? 1 : Step), fontSize(FontSize)
        {
            if (LogScale && min < 1) min = 1;    // log10(0) is undefined
            if (max <= min) max = min + 1;       // avoid divide by zero
            if (*value < min) *value = min;      // keep the starting value in range
            if (*value > max) *value = max;
        }
    };
}