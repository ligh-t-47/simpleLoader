#Compile the launch.c by linking it with the lib_simpleloader.so

#Provide the command for cleanup

all:
        gcc -m32 -o launch launch.c -I../loader -L../loader -l:lib_simpleloader.so -Wl,-rpath,'$$ORIGIN'

clean:
        rm -f launch



