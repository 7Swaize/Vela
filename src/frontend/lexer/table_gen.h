#ifndef VELA_TABLE_GEN_H
#define VELA_TABLE_GEN_H

#include <array>
#include <cstdint>
#include <string_view>

namespace vela::lex {
    struct NibblesTable {
        alignas(16) std::array<uint8_t, 16> high;
        alignas(16) std::array<uint8_t, 16> low;
        alignas(16) std::array<uint8_t, 16> ws;
    };
} // namespace vela::lex

namespace vela::lex::detail {
    struct Rect {
        int bit;
        std::string_view members;
    };

    // ASCII grid used for classification.
    // Each class bit in kRects is a rectangle: (set of rows) x (set of columns).
    //
    //        0  1  2  3  4  5  6  7  8  9  A  B  C  D  E  F   <- column (low nibble)
    //   2 |  SP !  "  #  $  %  &  '  (  )  *  +  ,  -  .  /
    //   3 |  0  1  2  3  4  5  6  7  8  9  :  ;  <  =  >  ?
    //   4 |  @  A  B  C  D  E  F  G  H  I  J  K  L  M  N  O
    //   5 |  P  Q  R  S  T  U  V  W  X  Y  Z  [  \  ]  ^  _
    //   6 |  `  a  b  c  d  e  f  g  h  i  j  k  l  m  n  o
    //   7 |  p  q  r  s  t  u  v  w  x  y  z  {  |  }  ~  DEL
    //   ^
    //   row (high nibble)
    //
    //
    // Updated representation of class bit per cell ('.' = no class).
    //
    //        0  1  2  3  4  5  6  7  8  9  A  B  C  D  E  F
    //   2 |  .  4  .  .  4  4  4  .  4  4  4  4  4  4  4  4
    //   3 |  3  3  3  3  3  3  3  3  3  3  7  5  5  5  5  7
    //   4 |  .  0  0  0  0  0  0  0  0  0  0  0  0  0  0  0
    //   5 |  1  1  1  1  1  1  1  1  1  1  1  6  .  6  6  2
    //   6 |  .  0  0  0  0  0  0  0  0  0  0  0  0  0  0  0
    //   7 |  1  1  1  1  1  1  1  1  1  1  1  5  5  5  5  .
    inline constexpr std::array kRects = {
        Rect{.bit = 0, .members = "ABCDEFGHIJKLMNOabcdefghijklmno"}, // ident
        Rect{.bit = 1, .members = "PQRSTUVWXYZpqrstuvwxyz"}, // ident
        Rect{.bit = 2, .members = "_"}, // ident
        Rect{.bit = 3, .members = "0123456789"}, // ident
        Rect{.bit = 4, .members = "!$%&()*+,-./"}, // punct
        Rect{.bit = 5, .members = ";<=>{|}~"}, // punct
        Rect{.bit = 6, .members = "[]^"}, // punct
        Rect{.bit = 7, .members = ":?"} // punct
    };

    // Whitespace is not part of the main table, since a proper (non-overlapping) rectangle
    // cannot be formed over the needed characters.
    inline constexpr std::string_view kWhiteSpace = " \t\n\r";

    consteval NibblesTable compute_tables() {
        NibblesTable table{};

        for (const auto &[bit, members]: kRects) {
            uint16_t rows = 0, cols = 0;

            for (const char c: members) {
                rows |= 1u << (static_cast<uint8_t>(c) >> 4);
                cols |= 1u << (static_cast<uint8_t>(c) & 0x0F);
            }

            for (std::size_t i = 0; i < 16; ++i) {
                if (rows >> i & 1) {
                    table.high[i] |= static_cast<uint8_t>(1u << bit);
                }

                if (cols >> i & 1) {
                    table.low[i] |= static_cast<uint8_t>(1u << bit);
                }
            }
        }

        for (const char c: kWhiteSpace) {
            table.ws[static_cast<uint8_t>(c) & 0x0F] = static_cast<uint8_t>(c);
        }

        return table;
    }
} // namespace vela::lex::detail

namespace vela::lex {
    inline constexpr NibblesTable kTables = detail::compute_tables();
} // namespace vela::lex

#endif // VELA_TABLE_GEN_H
