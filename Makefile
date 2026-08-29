#Create 32-bit executable for fib.c by using the gcc flags as mentioned in the PDF
#Provide the command for cleanup

all:
        gcc -m32 -no-pie -nostdlib -o fib fib.c

clean:
        -rm -f fib

