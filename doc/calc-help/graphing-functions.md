# Graphing functions

## GraphingLibrary

The Graphing section of the library holds tools to look at a function on the
screen of the calculator, and to show what was seen to someone else:

* [Visuf](#visuf): travel in the graph of a function of one variable, with a
  crosshair, a zoom, and keys that give the slope, a root, the extrema;
* [VisuFxjxi](#visufxjxi): the same for a function of several variables,
  along one of them, the others being held;
* [VisuF2D](#visuf2d): travel on the map of a function of several
  variables, as contour lines over two of them, with the gradient, the
  extrema, and cuts through the crosshair;
* [Anim](#anim): play an animation, either a travel recorded by Visuf or by
  VisuF2D, or screens saved in files.

**Prototypes.** These tools are being tried by the testers: their keys and
what they return may still change.

**Key positions.** A list of keys is a list of key positions, as for PerTbl
and for key assignments: the row, then the column. On the DM42 and the DM32,
the top row of menu keys is 11 to 16, ENTER is 41, the keys 7, 8 and 9 are
52, 53 and 54, the keys 4, 5 and 6 are 62, 63 and 64, the keys 1, 2 and 3
are 72, 73 and 74, the key 0 is 82, ▲ and ▼ are 51 and 61, × is 65, and
the quote key, at the right end of the second row, is 26.

## Visuf

Travel in the graph of a function f(x): the curve is drawn over an interval,
a crosshair follows it, and the keys move the crosshair, shift the window,
zoom in and out, and ask for the slope, a root or the extrema.

Stack: the function, as an expression of a lowercase x, then the interval ▶
the point under the crosshair when leaving, as a list { x y }.

**The interval.** Either two numbers, xmin then xmax, or one interval in any
of its four forms: a…b, a centre and a half-width c±d, a centre and a
percentage c±p%, or m±σs, taken as m−s to m+s.

**The screen.** The top line shows the crosshair, as x and y, or the answer
to the last menu key. The curve is drawn through 81 points. The vertical
scale follows the curve; near a pole, the few values far beyond the others
are cut off. The bottom line is the menu. When Visuf starts, and whenever a
key that has no role is pressed, the top line recalls the keys.

**Moving.**

* 4 and 6 move the crosshair to the left and to the right, by 1/40 of the
  width; the window follows when the crosshair reaches an edge.
* 7 and 9 shift the window by half its width, to the left and to the right,
  and the crosshair with it.
* ▲ and ▼ zoom in and out by a factor of 2 around the crosshair.
* 5 centres the window on the crosshair.
* 0 comes back to the interval given at the start.
* ← undoes the last key, or the last group, that moved the window or the
  crosshair, up to 20 times. Shift F1 does the same.
* ENTER leaves Visuf.

**Groups and repeats.**

* The quote key opens a group of keys, and closes it. While the group is
  open, its keys are only shown on the top line. When it is closed, they are
  all done at once, and the curve is drawn once: on a calculator, where each
  drawing takes time, a long move then costs a single drawing.
* × then a number, then a key or a group, does it that many times: × 3 ▲
  zooms in three times. The number ends at the first key that is not a
  digit. A key that is a digit therefore goes in a group: × 5, the quote
  key, 6, and the quote key again, move five times to the right.
* While a group is open, ← removes its last key.
* A number repeats the keys that move, shift, zoom, centre or undo. The other
  keys are done once, after the curve is drawn as it is then.

**The menu.** The six keys under the screen:

* Dom shows the interval now on the screen.
* Ctr shows the point at the centre of the window.
* Slope shows the slope at the crosshair, and draws a right triangle whose
  hypotenuse is the tangent.
* Root looks for the root nearest to the crosshair, and moves the crosshair
  there.
* MnMx shows the smallest and largest values drawn, and where they are. It
  marks them ▼ and ▲, filled; the other points lower or higher than their
  two neighbours get hollow marks, as in Exmnf.
* Shot saves the screen in the file Visuf1.bmp, then Visuf2.bmp and so on,
  in the directory named data. The numbers start again from 1 each time
  Visuf is started.

The triangle and the marks are gone at the next key.

**Recording a travel.** The key 1 opens a list of keys and the key 3 closes
it; a dot at the top right shows that the keys are being recorded. When
Visuf is left, the travel is put on the stack above the point, as a list
{ 'f(x)' xmin xmax x { keys } }: the function, the window and the crosshair
at the moment the list was opened, and the keys pressed since. Opening a
list again starts a new one.

**Playing a travel.** A travel given alone to Visuf is played again, one key
every half second, then the keyboard takes over. A sixth element added to
the list is the number of seconds between two keys. Anim plays a travel and
comes back to the stack.

**A list of keys.** As for PerTbl, a plain list of key positions given after
the interval is played at once, then the keyboard takes over. This is how a
program can use Visuf: with ENTER, 41, at the end of the list, Visuf comes
back without waiting for a key. In a list, a group is a sub-list, and a
repeat is 65, the key ×, then the number, then the key or the sub-list:
{ 65 3 { 64 51 } } is three times to the right and zoom in. A travel records
the groups and the repeats in this form.

**What to know.**

* EXIT cannot be caught by a program: it suspends Visuf, as during any Wait,
  and the stack shows the key position 81. Continue then leaves Visuf.
* Where f has no value, as 1/x at 0, the curve has a gap, and the crosshair
  shows y=?.
* The extrema are those of the 81 points drawn, refined by a parabola
  through three points: good for looking, not a search at full precision.
* The angle mode is not part of a travel: a travel recorded in radians is
  to be played in radians.
* Root leaves the variable x as it was.

**Leaving.** When Visuf is left, its last screen stays until a key is
pressed, without the crosshair. In the place of the menu, whose keys no
longer answer, a line says what stopped Visuf: ENTER from the keyboard, or
ENTER, 41, at the end of the sequence of keys that was played. The key
pressed then only brings the stack back.

**The examples.** The examples 1 to 7 and 9 end with ENTER, 41, so that
they come back by themselves. In the examples 1, 2, 6 and 9, the list of keys
is played at once: take it away to stay in Visuf with the keyboard. The
examples 3,
4, 5 and 7 are travels, played slowly enough to be watched: take the 41
away from their keys, and the keyboard takes over at the end of the
travel. The example 8 has no ENTER: it leaves you in Visuf.

**1)** A cubic. Four moves to the right, the slope, and leave:

```rpl
'x^3-3*x' -3 3 { 64 64 64 64 13 41 } ⓁVisuf
```

**2)** A root. The interval is given as a centre and a half-width,
and the Root key finds √2:

```rpl
'x^2-2' 1±1 { 14 41 } ⓁVisuf
```

**3)** A bell curve. The extrema, then five moves to the right, to
the point of inflection, and the slope there:

```RPL
{ 'exp(-x^2/2)' -4 4 0 { 15 64 64 64 64 64 13 41 } 0.4 } ⓁVisuf
```

**4)** A pole. At the start the crosshair is on 0, where 1/x has no
value; the vertical scale leaves the largest values out. Two moves to the
right, the slope, and a zoom:

```RPL
{ '1/x' -2 2 0 { 64 64 13 51 41 } 0.4 } ⓁVisuf
```

**5)** A function that has values on a part of the interval only, a
half circle of radius 2. Five moves to the left, and the tangent:

```RPL
{ '√(4-x^2)' -3 3 0 { 15 62 62 62 62 62 13 41 } 0.4 } ⓁVisuf
```

**6)** Record a travel: the key 1 opens the list, the key 3 closes
it. The travel comes above the point:

```rpl
'x*exp(-x)' 0 8 { 72 62 62 62 62 13 51 15 74 41 } ⓁVisuf
```

**7)** Play a travel on a curve with a corner: the slope before the
corner, a zoom, the slope after it:

```RPL
{ 'abs(x^2-1)' -2 2 0.8 { 13 64 64 64 64 64 64 13 51 15 41 } 0.4 } ⓁVisuf
```

**8)** Stay in Visuf, on a curve whose local extrema are not the global
ones. There is no ENTER at the end of the keys: MnMx is asked for, then the
keyboard is yours. The curve has two dips of different depths and a bump
between them. The filled marks are the lowest and the highest points drawn:
the left dip, and the right edge of the window. The hollow marks are the
bump and the other dip. Move, zoom, ask again; ENTER leaves Visuf.

```RPL
'x^4-3*x^2+x' -2 2 { 15 } ⓁVisuf
```

**9)** A group done three times: a move to the right and a zoom, three
times over, with a single drawing; then the slope there:

```rpl
'sin(x)/x' -720 720 { 65 3 { 64 51 } 13 41 } ⓁVisuf
```

**10)** Undo: two moves to the right, then a group that zooms in and moves;
the key ←, 45, undoes the whole group, and the interval is −1 to 1 again:

```rpl
'x^2' -1 1 { 64 64 { 51 64 } 45 11 41 } ⓁVisuf
```

See also: [VisuFxjxi](#visufxjxi), [Anim](#anim), [Exmnf](#exmnf)

## VisuFxjxi

Travel in the graph of a function of several variables along one of them,
the other variables being held at given values: Visuf for F(x1, …, xn).

Stack: the function, then one value for each variable ▶ the point under the
crosshair when leaving, as a list { x y }, x being the free variable.

**The function and its values.** As for ΔRFxjxi and ExmnFxjxi, F is written
with the names x1, x2, … xn, and the values follow in the order Xn … X2 X1,
the value of x1 last. Exactly one value is an interval, in any of its four
forms: it names the free variable and gives the window. The other values are
numbers, at which their variables are held.

**What happens.** VisuFxjxi puts the numbers in F, writes the free variable
as x, and hands the function of x to Visuf. The keys, the menu, the list of
keys in level 1 and the recording of a travel are those of Visuf. A travel
recorded there holds the function of x: Visuf and Anim play it as it is.

**What to know.**

* With two intervals, use VisuF2D, which draws a map of F over two
  variables; with more, ExmnF2D or ExmnFxjxi; with none, there is nothing to
  draw.
* To look along another variable, give the interval to that one and a number
  to the others.
* The top line shows the free variable as x, whatever its name in F.

**1)** The height of a stone thrown upwards, x2·x1 − 4.9·x1², where
x1 is the time and x2 the speed at the start. Along the time, at 20 m/s: the
extrema give the top of the flight, 20.4 m after 2.04 s:

```rpl
'x2*x1-4.9*x1^2' 20 0…4.1 { 15 41 } ⓁVisuFxjxi
```

**2)** The same function along the speed, 2 s after the start: a
straight line, whose slope is the time:

```rpl
'x2*x1-4.9*x1^2' 10…30 2 { 13 41 } ⓁVisuFxjxi
```

**3)** Three variables, the first one free, the others held at 2
and 5. The travel is recorded: it holds the function of x that Visuf drew:

```rpl
'x1*x2+x3^2' 5 2 1…3 { 72 64 64 13 74 41 } ⓁVisuFxjxi
```

See also: [Visuf](#visuf), [VisuF2D](#visuf2d), [ExmnFxjxi](#exmnfxjxi),
[ExmnF2D](#exmnf2d)

## VisuF2D

Travel on the map of a function of several variables: contour lines over two
of its variables, the others being held, with a crosshair, a zoom, the
gradient, the extrema, and cuts through the crosshair handed over to Visuf.

Stack: the function, then one value for each variable ▶ the point under the
crosshair when leaving and the value of F there, as a list { x y F }.

**The function and its values.** As for ΔRFxjxi and ExmnF2D, F is written
with the names x1, x2, … xn, and the values follow in the order Xn … X2 X1,
the value of x1 last. Exactly two values are intervals, in any of their four
forms: they name the two free variables and give the window. The one with
the smaller index runs across the screen, the other one upwards. The other
values are numbers, at which their variables are held.

**The screen.** The map is a slice of F parallel to two of its axes. F is
computed at 25 × 13 points of the window, and seven contour lines are drawn
at 1/8, 2/8 … 7/8 of the way from the smallest to the largest of these
values, as on a map: close together where F changes fast. Near a pole, the
few values far beyond the others are left out of the levels. While the map
is computed, a line grows under the top line. The top line then shows the
crosshair, with the names of the two variables, and F there, or the answer
to the last menu key. The bottom line is the menu. When VisuF2D starts, and
whenever a key that has no role is pressed, the top line recalls the keys.

**Moving.**

* 4 and 6 move the crosshair to the left and to the right, 8 and 2 up and
  down; the window follows when the crosshair reaches an edge.
* 7 and 9 shift the window by half its width, to the left and to the right,
  and the crosshair with it.
* ▲ and ▼ zoom in and out by a factor of 2 around the crosshair.
* 5 centres the window on the crosshair.
* 0 comes back to the intervals given at the start.
* ← undoes the last key, or the last group, that moved the window or the
  crosshair, up to 20 times. Shift F1 does the same.
* ENTER leaves VisuF2D.

Moving the crosshair inside the window is immediate; each change of window
computes the map again.

**Groups and repeats.** As for Visuf: the quote key opens a group of keys
and closes it, and the keys of the group are done at once, the map being
computed once; × then a number, then a key or a group, does it that many
times. Before the key Cut1°, alone or alone in a group, the number is the
angle of the cut.

**The menu.** The six keys under the screen:

* Dom shows the two intervals now on the screen.
* Grad shows the gradient at the crosshair, its two partial derivatives, and
  draws an arrow up the steepest slope, across the contour lines.
* MnMx shows the smallest and largest values of the map, and where they are.
  It marks them ▼ and ▲, filled; a point of the map lower or higher than its
  eight neighbours gets a hollow mark, as in ExmnF2D. These extrema are
  those of the 325 points of the map, good for looking: to search for the
  extrema of F, use ΔRFxjxi or ExmnF2D.
* CutX hands over to Visuf the curve along the first variable, through the
  crosshair, the second one being held there. Leaving Visuf with ENTER comes
  back to the map, with the crosshair where Visuf left it.
* Cut1° does the same along a line through the crosshair, at an angle
  counted from the first variable towards the second one, in degrees
  whatever the angle mode. The angle is 90° at first: the cut along the
  second variable. A number before the key gives another angle, which is
  kept: × 3 0 Cut1° is a cut at 30°. The key first shows the line on the map;
  pressed again, it makes the cut. Another angle can be given before that;
  any other key gives the cut up. The angle is counted in the units of the
  variables: on the screen it looks different if their scales differ. At
  any angle but 90°, Visuf shows the curve over the distance from the
  crosshair along the line, and the line stays on the map until the next
  key.
* Shot saves the screen in the file VisuF2D1.bmp, then VisuF2D2.bmp and so
  on, in the directory named data.

The arrow and the marks are gone at the next key.

**Lists of keys and travels.** As for Visuf. A plain list of key positions
given after the values is played at once, then the keyboard takes over. The
key 1 opens a list of keys and the key 3 closes it; the travel then comes on
the stack above the point, as a list
{ 'G(x,y)' xmin xmax ymin ymax x y { keys } }, where G is F with its two
free variables written x and y. A travel given alone to VisuF2D is played
again, one key every half second, then the keyboard takes over; a ninth
element added to the list is the number of seconds between two keys. Anim
plays a travel and comes back to the stack. In a list of keys, a cut is
shown for the time of one key, then the map comes back; the keys pressed
inside a cut are not part of the travel. Groups and repeats are written as
for Visuf, and 65 30 15 is the cut at 30°.

**What to know.**

* The values are plain numbers, without units, and the angles are in the
  current angle mode.
* **Looking is not searching.** The extrema shown by MnMx are those of the
  325 points of the map, no finer than its grid: a narrow peak between two
  points is not seen. ΔRFxjxi and ExmnF2D search for the extrema of F over
  the whole box; VisuF2D is there to look at what they find.
* ExmnF2D chooses its slice, through the minimum and the maximum of F;
  VisuF2D shows the slice that is asked for. Each one helps to read the
  other.
* The angle of a cut is taken in the plane of the two variables. On the
  screen the line looks steeper or flatter, unless both variables have the
  same scale there.
* Where F has no value, the map has a hole, and the crosshair shows F=?.
* When VisuF2D is left, its last screen stays until a key is pressed, and a
  line says what stopped it, as for Visuf.
* EXIT suspends VisuF2D, as it does for Visuf; Continue then leaves it.

**The examples.** The examples 1 to 4 and 7 end with ENTER, 41, so that they
come back by themselves: take the 41 away, or the whole list, to stay on the map
with the keyboard. The example 4 is a travel, played slowly enough to be
watched. The examples 5 and 6 have no ENTER: they leave you on the map.

**1)** A saddle. Four moves to the right, two moves up, and the gradient:
the arrow goes down to the right, across the contour lines:

```rpl
'x1^2-x2^2' -1…1 -1.5…1.5 { 64 64 64 64 53 53 12 41 } ⓁVisuF2D
```

**2)** A bowl, the intervals given as a centre and a half-width. The
extrema: the bottom of the bowl at x1 = 1 and x2 = 2, and the highest point
at a corner of the map:

```rpl
'(x1-1)^2+(x2-2)^2' 2±1 1±1 { 13 41 } ⓁVisuF2D
```

**3)** Three variables, the third one held at 2. A travel is recorded: it
comes above the point, and holds the function of x and y that was drawn:

```rpl
'x3*(x1-1)^2+x2' 2 0…1 0.5…1.5 { 72 62 62 73 12 74 41 } ⓁVisuF2D
```

**4)** Play a travel on a bump, a key every 0.8 second: the gradient, the
cut along x, the cut along y, each one drawn by Visuf, then the extrema:

```RPL
{ 'exp(-(x^2+y^2))' -1 2 -1.5 1.5 0.8 0 { 12 14 15 13 41 } 0.8 } ⓁVisuF2D
```

**5)** Stay on the map, over two bumps of different heights. There is no
ENTER at the end of the keys: MnMx is asked for, then the keyboard is yours.
The filled mark is on the higher bump, the hollow one on the lower bump,
which is only a local maximum. Move to a bump, cut it along x or along y,
come back with ENTER; ENTER on the map leaves VisuF2D.

```RPL
'exp(-((x1-1)^2+x2^2))+0.6*exp(-((x1+1)^2+x2^2))' -1.5…1.5 -2.5…2.5
{ 13 } ⓁVisuF2D
```

**6)** Two bumps and two hollows around a saddle at the origin, as a travel
played a key every 1.8 second: two moves up, the gradient, the cut along x,
the cut along y, then the extrema. There is no ENTER at the end of the keys:
the keyboard is then yours.

```RPL
{ 'sin(x·y)·exp(-(x^2+y^2))' -1 2 -1.5 1.5 0.8 0
{ 53 53 12 14 15 13 } 1.8 } ⓁVisuF2D
```

**7)** A group, then a cut at 30°. The three moves of the group are done at
once; the cut goes through the crosshair, up to the right, and its line
stays on the saddle when the map comes back:

```rpl
'x1^2-x2^2' -1…1 -1.5…1.5 { { 64 64 53 } 65 30 15 41 } ⓁVisuF2D
```

See also: [Visuf](#visuf), [VisuFxjxi](#visufxjxi), [Anim](#anim),
[ExmnF2D](#exmnf2d)

## Anim

Play an animation on the screen: a travel recorded by Visuf or by VisuF2D,
or screens saved in files, shown one after another.

Stack: what to play ▶ the same, left on the stack, so that Anim pressed
again plays the animation again. What to play is one of:

* a number n: the screens Visuf1.bmp to Visufn.bmp, as the Shot key of Visuf
  saves them, half a second each;
* a name and a number, "name" n: the files name1.bmp to namen.bmp of the
  directory named data, half a second each;
* a list { "name" n t }: the same, t seconds each. With t equal to 0, each
  screen stays until a key is pressed;
* a travel { 'f(x)' xmin xmax x { keys } }, as Visuf leaves it when keys
  were recorded. Visuf plays it, one key every half second, and comes back
  to the stack. A sixth element added to the travel is the number of seconds
  between two keys;
* a travel { 'G(x,y)' xmin xmax ymin ymax x y { keys } }, as VisuF2D leaves
  it. VisuF2D plays it in the same way; a ninth element is the number of
  seconds between two keys.

**What to know.**

* The screens must exist: with a number larger than the number of files,
  Anim stops on the first missing file.
* A screen smaller than the display is shown at its centre.
* A travel is played in the current angle mode.

**1)** Play a travel, a key every 0.3 second: three moves to the
right, the slope, the extrema, a zoom:

```RPL
{ 'x^3-3*x' -3 3 0 { 64 64 64 13 15 51 15 } 0.3 } ⓁAnim
```

**2)** Save three screens of a bell curve with the Shot key, 16,
zooming in between, then show them one after another:

```RPL
'exp(-x^2/2)' -4 4 { 16 51 16 51 16 41 } ⓁVisuf Drop
3 ⓁAnim
```

**3)** The same three screens, a tenth of a second each:

```rpl
'exp(-x^2/2)' -4 4 { 16 51 16 51 16 41 } ⓁVisuf Drop
{ "Visuf" 3 0.1 } ⓁAnim
```

**4)** Play a travel on a map, a key every 0.6 second: the extrema of a
saddle, three moves to the right, the gradient, and a zoom:

```RPL
{ 'x^2-y^2' -1 1 -1.5 1.5 0 0 { 13 64 64 64 12 51 12 } 0.6 } ⓁAnim
```

See also: [Visuf](#visuf), [VisuFxjxi](#visufxjxi), [VisuF2D](#visuf2d)
