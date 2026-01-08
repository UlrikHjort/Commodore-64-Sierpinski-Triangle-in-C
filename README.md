# Commodore 64 Sierpinski Triangle in C

**[Sierpinski Triangle](https://en.wikipedia.org/wiki/Sierpi%C5%84ski_triangle)** implementation for Commodore 64 in C. Compile with cc65 and run on an emulator (e.g VICE) or on real hardware. 

Random and plot functions was turned into macros since they didn't inline very well for some (unknown) reason. As macros there is a significant 
performance boost.

## Building and Running
Just type make and a disk image is created that can be loaded directly into e.g VICE
 
## Requirements: 
cc65 compiler and c1541 disk image maintenance program
