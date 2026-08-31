# SimpleLoader : An ELF Loader in C from Scratch
In this assignment, we implemented a simple ELF Loader in C that takes an ELF executable as input, loads its required segment into memory, and runs it.

## Working of the Loader
1. We use open() to open the ELF executable and assign its file descriptor.
2. Then we create pointers `ehdr` and `phdr` to two structs `Elf32_Ehdr` and `Elf32_Phdr`, which are representing the ELF Header and a Program Header entry respectively.
3. We use `malloc` to allocate memory to ehdr and use `pread()` to copy the ELF Header from the ELF File onto it.
4. Then we use `malloc` to assign memory to `phdr` to load the Whole Program Header Table and then use `pread()` to copy the contents from the ELF File onto it.
5. Then we iterate trhough the Program Header Table to find the `PT_LOAD` segment which contains our entrypoint `e_entry`.
6. Then we allocate memory of size `p_memsz` using `mmap` and copy our `PT_LOAD` segment into it using `pread()` at `p_offset`. 
7. THen we calculate our entry-point address into the memory using `e_entry` and `p_vaddr`, then we make it into a function pointer.
8. Then we call `_start()` and we get the returned value in our terminal.
9. After execution, the cleanup function is run which frees the memory allocated during loading into `ehdr`, `phdr` and `virtual_mem`.

## How to Run
1. Go to our main project directory which contains all other folders.
2. Type `make clean` to delete any previous files obtained from running.
3. Type `make`.
4. Type `./bin/launch test/fib` to get our answer.

## Github Repository
https://github.com/ligh-t-47/simpleLoader

## AI Usage
1. We used AI to increase our understanding of the assignment.
2. We used AI to learn the required C Syntax which included `open()`, `pread()`, `mmap()`, `ehdr`, `phdr` and function pointers.
3. We used AI to learn how to make Makefiles.

## Contributions
1. Deepak Kumar (2025168) : Made the directory structure, did steps 1, 2 of the loader implementation, fixed loader.h and launch.c, created makefiles and this README document.
2. Ansh Dalal (2025080) : Did steps 3, 4, 5, 6 of the loader implementation, along with the loader cleanup and eror handling.
