# Vectrex DEMO

To better understand **Vectrex** console <https://pl.wikipedia.org/wiki/Vectrex>, I decide to write a simple demo, consisting of multipe stages.

## Scenes

Audio planning in the background is loosely based on **Free Bird** by **Lynyrd Skynyrd**.

### Cube 3D Rotation

In this demo I have tested Vectrex hardware capability for 3D transformation.
A 3D cube is sqashed into flat plane and then unsquashed back into cube, while beging rotated around Y axis and beging slightly tilted all in real time.

### Spining Rat

A 3D Rat spinning horizontally and that is pretty much it. This time rat's model frames are precalculated for smoother animation.
Model has been downloaded from <https://poly.pizza/m/6hsesZHvcPI> then decimated using **Blender** software.
Each frames has been rendered using **Blender** software with Freestyle rendering engine.

### Tunnel

A scene showing moving through wrap tunnel, it is utilizing scalling and drawing of patterned lines, all done within hardware.

### Wave

A scene showing dots moving in sinusoidal pattern. It is using hardware's patterned lines to achive ilusion of drawing individiual dots.
Lines positions are precalculated for optimization.

### Asteroids

A scene showing a movement in small asteroids field. It is using hardware scalling to simulate perspective, for optimization purposes an orthogonal view which is sufficient for this demo.

### Saturn

It shows Saturn planet with rings, which are draw using patterned lines. But demo has a little twist to it.

## AI usage

Claude AI has been used to create this demo. But only to get audio pipeline working and as an advice for Vectrex SDK.
