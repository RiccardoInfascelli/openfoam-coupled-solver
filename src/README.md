## Creating a Library and adding it to the Allwmake File for compilation

# Create Library

`cd src`
`mkdir libName`
`cd libName`
Here you can create your library files. To be compiled there needs to be a .C file that represents the library itself.
`mkdir Make`
`cd Make`
`touch files`
`touch options`

In files, list all the .C files that need to be compiled followed by:
`LIB = $(FOAM_USER_LIBBIN)/libName`
to create the library.

The library will be created in the `lib` directory of the user's OpenFOAM installation (cd $FOAM_USER_LIBBIN and you will see the library).

In options, list the compilation flags. For example:

```
EXE_INC = \
    -I$(WM_PROJECT_DIR)/src/OpenFOAM/lnInclude \
    -I$(WM_PROJECT_DIR)/src/finiteVolume/lnInclude \
    #Every openfoam or homemade library you need to include

LIB_LIBS = \
    -lfiniteVolume \
    -lOpenFOAM
```

The creation of the library is now complete.

If you want to quickly compile the library, you can run `wmake libName` outside the `Make` directory.

# Create Executable

`cd applications/path_to_your_application`
`mkdir exeName`
`cd exeName`
Here you can create your executable files. To be compiled there needs to be a .C file that represents the executable itself.
`mkdir Make`
`cd Make`
`touch files`
`touch options`

In files, list all the .C files that need to be compiled followed by:
`EXE = $(FOAM_USER_APPBIN)/exeName`
to create the executable.

The library will be created in the `bin` directory of the user's OpenFOAM installation (cd $FOAM_USER_APPBIN and you will see the executable).

In options, list the compilation flags. For example:

```
EXE_INC = \
    -I$(WM_PROJECT_DIR)/src/OpenFOAM/lnInclude \
    -I$(WM_PROJECT_DIR)/src/finiteVolume/lnInclude \
    #Every openfoam or homemade library you need to include (the following is an examples for a homemade library).
    -I/path_to_your_repo/aeroHPCgroupB/src/libName/lnInclude

EXE_LIBS = \
    -lfiniteVolume \
    -lOpenFOAM \
    -L $(FOAM_USER_LIBBIN) -llibName # To Include a homemade library
```
The creation of the executable is now complete.

If you want to quickly compile the and run it, you can run `wmake exeName` outside the `Make` directory.

You can now run the executable with `exeName`

# Add a new library or executable to the `Allwmake` file:

You need to modify either `src/Allwmake` or `applications/path_to_your_application/Allwmake`.
Add the following line at the end:
`wmake $targetType libName`
or
`wmake $targetType exeName`
