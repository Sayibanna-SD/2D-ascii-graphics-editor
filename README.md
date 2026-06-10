# 2D ASCII Graphics Editor

A menu-driven 2D graphics editor written in C that draws shapes on an 80×30 character canvas using `*` and `_`.

## Features

- Canvas background filled with `_`
- Shape outlines drawn with `*`
- Add and delete objects dynamically
- Canvas auto-updates after every change

## Shapes Supported

| Shape | Input Required |
|-------|---------------|
| Circle | Centre (x, y) and radius |
| Rectangle | Top-left and bottom-right corners |
| Line | Start and end points |
| Triangle | Three vertex points |

## How to Compile

```bash
gcc -Wall -o graphics_editor graphics_editor.c
```

## How to Run

```bash
./graphics_editor
```

## Menu Options

```
1. Display picture
2. Add circle
3. Add rectangle
4. Add line
5. Add triangle
6. List objects
7. Delete object
8. Clear all
0. Quit
```

## Canvas Coordinates

- x = column → 0 (left) to 79 (right)
- y = row    → 0 (top)  to 29 (bottom)

## Example Output

```
+--------------------------------------------------------------------------------+
|________________________________________________________________________________|
|______________________________________*****_____________________________________|
|____________________________________**_____**___________________________________|
|___________________________________*_________*__________________________________|
|__________________________________*___________*_________________________________|
|_________________________________*_____________*________________________________|
|_________________________________*_____________*________________________________|
|________________________________*_______________*_______________________________|
+--------------------------------------------------------------------------------+
```

## Algorithm Notes

- **Circle** – Bresenham's circle algorithm (smooth, no gaps)
- **Line** – Bresenham's line algorithm (steep lines step row-by-row, shallow step col-by-col)
- **Rectangle** – Four lines joined at corners
- **Triangle** – Three lines connecting vertices

## License

MIT License
