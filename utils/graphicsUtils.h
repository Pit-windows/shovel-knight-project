// ----------------------------------------------------------------
// From "Algorithms and Game Programming" in C++ by Alessandro Bria
// Copyright (C) 2023 Alessandro Bria (a.bria@unicas.it). 
// All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once

#include <ostream>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

namespace agp
{
    // Helper function to convert RGB to HSL
    inline static void RGBtoHSL(unsigned char r, unsigned char g, unsigned char b, float& h, float& s, float& l)
    {
        float rf = r / 255.0f;
        float gf = g / 255.0f;
        float bf = b / 255.0f;

        float max = std::max({ rf, gf, bf });
        float min = std::min({ rf, gf, bf });
        float delta = max - min;

        l = (max + min) / 2.0f;

        if (delta == 0.0f)
        {
            h = s = 0.0f; // Achromatic
        }
        else
        {
            s = l < 0.5f ? delta / (max + min) : delta / (2.0f - max - min);

            if (max == rf)
                h = (gf - bf) / delta + (gf < bf ? 6.0f : 0.0f);
            else if (max == gf)
                h = (bf - rf) / delta + 2.0f;
            else // max == bf
                h = (rf - gf) / delta + 4.0f;

            h /= 6.0f;
        }
    }

    // Helper function used in HSL to RGB conversion
    inline static float HueToRGB(float p, float q, float t)
    {
        if (t < 0.0f) t += 1.0f;
        if (t > 1.0f) t -= 1.0f;

        if (t < 1.0f / 6.0f)
            return p + (q - p) * 6.0f * t;
        if (t < 1.0f / 2.0f)
            return q;
        if (t < 2.0f / 3.0f)
            return p + (q - p) * (2.0f / 3.0f - t) * 6.0f;
        return p;
    }

    // Helper function to convert HSL back to RGB
    inline static void HSLtoRGB(float h, float s, float l, unsigned char& r, unsigned char& g, unsigned char& b)
    {
        float rf, gf, bf;

        if (s == 0.0f)
        {
            rf = gf = bf = l; // Achromatic
        }
        else
        {
            float q = l < 0.5f ? l * (1.0f + s) : l + s - l * s;
            float p = 2.0f * l - q;

            rf = HueToRGB(p, q, h + 1.0f / 3.0f);
            gf = HueToRGB(p, q, h);
            bf = HueToRGB(p, q, h - 1.0f / 3.0f);
        }

        r = static_cast<unsigned char>(std::round(rf * 255.0f));
        g = static_cast<unsigned char>(std::round(gf * 255.0f));
        b = static_cast<unsigned char>(std::round(bf * 255.0f));
    }

	// color class
	struct Color
	{
		// attributes
		unsigned char r, g, b, a;

		// constructors
		Color() : r(0), g(0), b(0), a(0) {}
		Color(
			unsigned char red,
			unsigned char green,
			unsigned char blue,
			unsigned char alpha = 255) : r(red), g(green), b(blue), a(alpha) {}
        Color(unsigned char* rgbData, bool alpha = false)
        {
            r = rgbData[0];
            g = rgbData[1];
            b = rgbData[2];
            a = alpha? rgbData[3] : 255;
        }
		Color(const Color& c) : r(c.r), g(c.g), b(c.b), a(c.a) {}

        // operator[] for non-const objects
        unsigned char& operator[](std::size_t index)
        {
            switch (index)
            {
                case 0: return r;
                case 1: return g;
                case 2: return b;
                case 3: return a;
                default: throw std::out_of_range("Color index out of range");
            }
        }

        // operator[] for const objects
        const unsigned char& operator[](std::size_t index) const
        {
            switch (index)
            {
                case 0: return r;
                case 1: return g;
                case 2: return b;
                case 3: return a;
                default: throw std::out_of_range("Color index out of range");
            }
        }

        // Equality operator==
        bool operator==(const Color& other) const
        {
            return r == other.r && g == other.g && b == other.b && a == other.a;
        }

        // Inequality operator!=
        bool operator!=(const Color& other) const
        {
            return !(*this == other);
        }

        Color adjustAlpha(int newAlpha) const
        { 
            Color newColor = *this;
            newAlpha = (std::min)(newAlpha, 255);
            newAlpha = (std::max)(newAlpha, 0);
            newColor.a = newAlpha;
            return newColor;
        }

        Color adjustBrightness(float factor) 
        {
            Color newColor = *this;

            if (factor < 0.0f) factor = 0.0f;

            newColor.r = (unsigned char)(std::min(r * factor, 255.0f));
            newColor.g = (unsigned char)(std::min(g * factor, 255.0f));
            newColor.b = (unsigned char)(std::min(b * factor, 255.0f));
            return newColor;
        }

        Color brighter()
        {
            float h, s, l;
            RGBtoHSL(r, g, b, h, s, l);

            // Adjust the lightness
            if (l < 0.5f)
                l = 0.7f; // Set lightness to 70% for darker colors
            else
                l = std::min(l + 0.3f, 1.0f); // Increase lightness for lighter colors

            // Convert back to RGB
            unsigned char newR, newG, newB;
            HSLtoRGB(h, s, l, newR, newG, newB);

            return Color(newR, newG, newB, a);
        }

		// string
		const std::string str() const { return std::string("(") + std::to_string(r) + ", " + std::to_string(g) + ", " + std::to_string(b) + ", " + std::to_string(a) + ")"; }
		friend std::ostream& operator << (std::ostream& os, const Color& c) { os << c.str(); return os; }
	};

    inline static Color distinctColor(int n)
    {
        static const std::vector<Color> colors = {
            {255, 255, 25},   // 0. yellow
            {0, 130, 200},    // 1. blue
            {60, 180, 75},    // 2. green
            {245, 130, 48},   // 3. orange
            {70, 240, 240},   // 4. cyan
            {145, 30, 180},   // 5. purple
            {230, 25, 75},    // 6. red
            {210, 245, 60},   // 7. lime
            {240, 50, 230},   // 8. magenta
            {0, 0, 128},      // 9. navy
            {128, 0, 0},      // 10. maroon
            {170, 110, 40},   // 11. brown
            {128, 128, 0},    // 12. olive
            {0, 128, 128},    // 13. teal
            {0, 0, 0},        // 14. black
            {255, 128, 128},  // 15. rosa tenue
            {128, 255, 128},  // 16. verde pastello
            {128, 128, 255},  // 17. lavanda
            {255, 160, 122},  // 18. salmone
            {210, 105, 30},   // 19. cioccolato
            {154, 205, 50},   // 20. verde oliva
            {70, 130, 180},   // 21. blu acciaio
            {238, 130, 238},  // 22. viola acceso
            {245, 222, 179},  // 23. beige
            {47, 79, 79},     // 24. grigio ardesia
            {255, 215, 0},    // 25. oro
            {128, 64, 0},     // 26. marrone scuro
            {64, 128, 128},   // 27. petrolio
            {192, 192, 192},  // 28. grigio chiaro
            {255, 0, 128}     // 29. rosa acceso
        };

        if (n >= 0 && n < colors.size())
            return colors[n];

        std::cerr << "Cannot generate " << n << "-th distinct color\n";
        return { 0, 0, 0 };  // fallback: nero
    }

}