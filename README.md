# PonGLe
## Description
It's pong. Made in OpenGl.

## Quickstart
### Dependencies
This project is built for Unix like machines, to get started you need
```
git make glfw glad
```
in whatever form those come in on your machine.
For **glad**, see [glad](https://glad.dav1d.de/). This project uses OpenGL version 3.3. Copy both the glad and KHR directories and paste them into your C include directory, this is typically located at `/usr/include/` on linux machines. For other OS's look up where your specific include path is and paste these directories in there.
For **git** and **make**, those can be installed with whatever package manager you use.
For **glfw**, depending on your OS, this is done with some variation of 
```
$ <pkg-manager> install glfw
```
#### Arch Linux
To install `glfw` on Arch, simply enter
```
$ pacman -S glfw
```
#### Debian/Ubuntu
To install `glfw` on Ubuntu, simply enter
```
$ apt install libglfw3
```
#### Fedora
To install `glfw` on Fedora, simply enter
```
$ dnf install glfw glfw-devel
```

### Building
If you want to play PonGLe, clone the repository using 
```
git clone https://github.com/reecemlrking/PonGle
```
cd into the repository using 
```
cd PonGle
```
use
```
make
``` 
to build. Wait for it to compile then run it with
```
./build/pong
```

