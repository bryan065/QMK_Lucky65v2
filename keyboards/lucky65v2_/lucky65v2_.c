/* Copyright (C) 2023 Westberry Technology Corp., Ltd
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include QMK_KEYBOARD_H

#ifdef RGB_MATRIX_ENABLE

// clang-format off

/*
 * Lucky65 V2 — 69 per-key LEDs (index shown in each key).
 *
 *  ┌────┬────┬────┬────┬────┬────┬────┬────┬────┬────┬────┬────┬────┬────┬────┬────┐
 *  │ 68 │ 67 │ 66 │ 65 │ 64 │ 63 │ 62 │ 61 │ 60 │ 59 │ 58 │ 57 │ 56 │ 55 │ 54 │    │
 *  │ ESC│  1 │  2 │  3 │  4 │  5 │  6 │  7 │  8 │  9 │  0 │  - │  = │BSPC│ INS│ MUTE│
 *  ├────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┤
 *  │ 39 │ 40 │ 41 │ 42 │ 43 │ 44 │ 45 │ 46 │ 47 │ 48 │ 49 │ 50 │ 51 │ 52 │ 53 │    │
 *  │ TAB│  Q │  W │  E │  R │  T │  Y │  U │  I │  O │  P │  [ │  ] │  \ │ DEL│    │
 *  ├────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┤
 *  │ 38 │ 37 │ 36 │ 35 │ 34 │ 33 │ 32 │ 31 │ 30 │ 29 │ 28 │ 27 │ 26 │ 25 │    │    │
 *  │CAPS│  A │  S │  D │  F │  G │  H │  J │  K │  L │  ; │  ' │ ENT│PGUP│    │    │
 *  ├────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┤
 *  │  6 │  7 │  8 │  9 │ 10 │ 11 │ 12 │ 13 │ 14 │ 15 │ 16 │ 17 │ 18 │ 19 │    │    │
 *  │LSFT│  Z │  X │  C │  V │  B │  N │  M │  , │  . │  / │RSFT│ UP │PGDN│    │    │
 *  ├────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┤
 *  │  5 │  4 │  3 │  2 │  1 │  0 │ 20 │ 21 │ 22 │ 23 │ 24 │    │    │    │    │    │
 *  │LCTL│LGUI│LALT│ SPC│ SPC│ SPC│ MO │RCTL│LEFT│DOWN│RIGHT│   │   │   │   │   │
 *  └────┴────┴────┴────┴────┴────┴────┴────┴────┴────┴────┴────┴────┴────┴────┴────┘
 *
 * Notes:
 *  - INS (54), DEL (53) and MUTE are wired to matrix row 4, cols 12/13/14
 *    (see the LAYOUT macro); MUTE has no LED.
 *  - The number row (LED 67..58) doubles as the battery bargraph.
 *  - Indicators: Caps lock = 38, Win-lock = 4, battery = 5,
 *    BT1/BT2/BT3 = 40/41/42, 2.4G = 43, USB = 44.
 */

led_config_t g_led_config = { {
    // Key matrix position -> LED index (NO_LED where there is no LED)
    {  68,  67,  66,  65,  64,  63,  62,  61,  60,  59,  58,  57,  56,  55, NO_LED },
    {  39,  40,  41,  42,  43,  44,  45,  46,  47,  48,  49,  50,  51,  52, NO_LED },
    {  38,  37,  36,  35,  34,  33,  32,  31,  30,  29,  28,  27,  26,  25, NO_LED },
    {   6,   7,   8,   9,  10,  11,  12,  13,  14,  15,  16,  17,  18,  19, NO_LED },
    {   5, NO_LED, 4, 3, 2, 1, 0, 20, 21, 22, 23, 24, 54, 53, NO_LED }
}, {
    // LED index -> physical position (0..68), labeled with the key it belongs to
    { 122, 64 },  //  0  SPC (right)
    {  90, 64 },  //  1  SPC (middle)
    {  58, 64 },  //  2  SPC (left)
    {  36, 64 },  //  3  LALT
    {  19, 64 },  //  4  LGUI  (Win-lock indicator)
    {   2, 64 },  //  5  LCTL  (battery blink)
    {   8, 48 },  //  6  LSFT
    {  31, 48 },  //  7  Z
    {  44, 48 },  //  8  X
    {  58, 48 },  //  9  C
    {  71, 48 },  // 10  V
    {  85, 48 },  // 11  B
    {  98, 48 },  // 12  N
    { 112, 48 },  // 13  M
    { 126, 48 },  // 14  ,
    { 139, 48 },  // 15  .
    { 153, 48 },  // 16  /
    { 168, 48 },  // 17  RSFT
    { 183, 48 },  // 18  UP
    { 197, 48 },  // 19  PGDN
    { 143, 64 },  // 20  MO (Fn)
    { 156, 64 },  // 21  RCTL
    { 170, 64 },  // 22  LEFT
    { 183, 64 },  // 23  DOWN
    { 197, 64 },  // 24  RIGHT
    { 197, 32 },  // 25  PGUP
    { 178, 32 },  // 26  ENT
    { 160, 32 },  // 27  '
    { 146, 32 },  // 28  ;
    { 132, 32 },  // 29  L
    { 119, 32 },  // 30  K
    { 105, 32 },  // 31  J
    {  92, 32 },  // 32  H
    {  78, 32 },  // 33  G
    {  64, 32 },  // 34  F
    {  51, 32 },  // 35  D
    {  37, 32 },  // 36  S
    {  24, 32 },  // 37  A
    {   5, 32 },  // 38  CAPS  (Caps-lock indicator)
    {   3, 16 },  // 39  TAB
    {  20, 16 },  // 40  Q  (BT1 blink)
    {  34, 16 },  // 41  W  (BT2 blink)
    {  48, 16 },  // 42  E  (BT3 blink)
    {  61, 16 },  // 43  R  (2.4G blink)
    {  75, 16 },  // 44  T  (USB blink)
    {  88, 16 },  // 45  Y
    { 102, 16 },  // 46  U
    { 115, 16 },  // 47  I
    { 129, 16 },  // 48  O
    { 143, 16 },  // 49  P
    { 156, 16 },  // 50  [
    { 170, 16 },  // 51  ]
    { 183, 16 },  // 52  BSLS
    { 197, 16 },  // 53  DEL
    { 197,  0 },  // 54  INS
    { 180,  0 },  // 55  BSPC
    { 163,  0 },  // 56  =
    { 149,  0 },  // 57  -
    { 136,  0 },  // 58  0  (battery bargraph)
    { 122,  0 },  // 59  9  (battery bargraph)
    { 109,  0 },  // 60  8  (battery bargraph)
    {  95,  0 },  // 61  7  (battery bargraph)
    {  81,  0 },  // 62  6  (battery bargraph)
    {  68,  0 },  // 63  5  (battery bargraph)
    {  54,  0 },  // 64  4  (battery bargraph)
    {  41,  0 },  // 65  3  (battery bargraph)
    {  27,  0 },  // 66  2  (battery bargraph)
    {  14,  0 },  // 67  1  (battery bargraph)
    {   0,  0 },  // 68  ESC
}, {
    // LED index -> flag (LED_FLAG_KEYLIGHT = 4 for all 69 LEDs)
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
    4, 4, 4, 4, 4, 4, 4, 4, 4
} };

// clang-format on
#endif