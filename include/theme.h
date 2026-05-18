#pragma once
#include <ftxui/screen/color.hpp>
#include <cmath>

namespace terry {

// GodzillaTheme — nuclear kaiju colour palette.
// Radioactive green + atomic blue breath + nuclear yellow flash.
struct TerryTheme {
    ftxui::Color background = ftxui::Color::RGB(0, 5, 2);
    ftxui::Color text       = ftxui::Color::RGB(0, 230, 50);   // radioactive green
    ftxui::Color highlight  = ftxui::Color::RGB(0, 160, 255);  // atomic blue (Godzilla breath)
    ftxui::Color dim        = ftxui::Color::RGB(0, 40, 12);    // dark green
    ftxui::Color error_col  = ftxui::Color::RGB(220, 50, 50);
    ftxui::Color death      = ftxui::Color::RGB(255, 220, 0);  // nuclear yellow (Godzilla moments)

    // Animated border: dark green → nuclear yellow → atomic blue, 4-second cycle
    ftxui::Color BorderColor(float t) const {
        struct RGB { uint8_t r, g, b; };
        static constexpr RGB stops[3] = {
            {0,   120, 25},   // dark radioactive green
            {255, 220, 0},    // nuclear yellow
            {0,   160, 255},  // atomic blue
        };
        float phase = std::fmod(t, 4.0f) / 4.0f * 3.0f;
        if (phase < 0.0f) phase += 3.0f;
        int i = static_cast<int>(phase) % 3;
        int j = (i + 1) % 3;
        float f = phase - std::floor(phase);
        auto lerp = [](int a, int b, float x) -> uint8_t {
            return static_cast<uint8_t>(a + static_cast<int>((b - a) * x));
        };
        return ftxui::Color::RGB(
            lerp(stops[i].r, stops[j].r, f),
            lerp(stops[i].g, stops[j].g, f),
            lerp(stops[i].b, stops[j].b, f)
        );
    }
};

} // namespace terry
