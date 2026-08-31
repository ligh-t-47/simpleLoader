#include "loader.h"

Elf32_Ehdr *ehdr;
Elf32_Phdr *phdr;
int fd;

void *virtual_mem;
int phdr_idx = -1;

/*
 * release memory and other cleanups
 */
void loader_cleanup() {
  	munmap(virtual_mem, phdr[phdr_idx].p_memsz);
	free(ehdr);
	free(phdr);
	close(fd);
}

/*
 * Load and run the ELF executable file
 */
void load_and_run_elf(char* exe) {
  
  // 1. Load entire binary content into the memory from the ELF file.

  	fd = open(exe, O_RDONLY);

    if ( fd < 0 ) {
		printf("Error :- Unable to open the file %s\n", exe);
		return;
  	}

	int ehdr_size = sizeof(Elf32_Ehdr);
	ehdr = malloc(ehdr_size);
	if (ehdr == NULL) {
		printf("Error :- Unable to allocate memory for ELF header\n");
		return;
	}
	if (read(fd, ehdr, ehdr_size) != ehdr_size) {
    	printf("Error :- Unable to read ELF header\n");
    	return;
	}
  
  // 2. Iterate through the PHDR table and find the section of PT_LOAD 
  //    type that contains the address of the entrypoint method in fib.c

	int phdr_size = ehdr -> e_phnum * sizeof(Elf32_Phdr);
	phdr = malloc(phdr_size);
	if (phdr == NULL) {
		printf("Error :- Unable to allocate memory for Program header\n");
		return;
	}

	
	if (pread(fd, phdr, phdr_size, ehdr->e_phoff) != phdr_size) {
    	printf("Error :- Unable to read program headers\n");
    	return;
	}

	for (int i = 0; i < ehdr -> e_phnum; i++) {
		if (phdr[i].p_type == PT_LOAD) {
			if (((ehdr -> e_entry) >= phdr[i].p_vaddr) && ((ehdr -> e_entry) < (phdr[i].p_vaddr + phdr[i].p_memsz))) {
        			phdr_idx = i;
        			break;
			}
		}
	}
	if (phdr_idx == -1) {
		printf("Error :- Unable to find any load segement which meets the criteria\n");
		return;
	}

  // 3. Allocate memory of the size "p_memsz" using mmap function 
  //    and then copy the segment content
  	virtual_mem = mmap(NULL, phdr[phdr_idx].p_memsz, PROT_READ|PROT_WRITE|PROT_EXEC, MAP_ANONYMOUS|MAP_PRIVATE, 0, 0);
  	if (virtual_mem == MAP_FAILED) {
		printf("Error :- Unable to allocate memory for the segment\n");
		return;
  	}
	if (pread(fd, virtual_mem, phdr[phdr_idx].p_filesz,
          phdr[phdr_idx].p_offset) != phdr[phdr_idx].p_filesz) {
    printf("Error :- Unable to read segment\n");
    return;
}
  
  // 4. Navigate to the entrypoint address into the segment loaded in the memory in above step

  	int offset = (ehdr -> e_entry) - (phdr[phdr_idx].p_vaddr);
  
  // 5. Typecast the address to that of function pointer matching "_start" method in fib.c.

  	void* entrypoint = (char *)virtual_mem + offset;
	int (*_start)() = (int (*)())entrypoint;
  
  // 6. Call the "_start" method and print the value returned from the "_start"
  
  	int result = _start();
  	printf("User _start return value = %d\n",result);
  
}
