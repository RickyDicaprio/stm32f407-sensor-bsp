#include <sys/stat.h>
#include <errno.h>
#include <stdint.h>

#undef errno
extern int errno;

/*
 * ITM (SWO) registers, used to send printf output to the SWV ITM Data Console.
 * Stimulus port 0 is the one the console listens to.
 */
#define ITM_STIM0   (*(volatile uint32_t*)0xE0000000UL)
#define ITM_TER     (*(volatile uint32_t*)0xE0000E00UL)
#define ITM_TCR     (*(volatile uint32_t*)0xE0000E80UL)

int _close(int file) {
    return -1;
}

int _fstat(int file, struct stat *st) {
    st->st_mode = S_IFCHR;
    return 0;
}

int _isatty(int file) {
    return 1;
}

int _lseek(int file, int ptr, int dir) {
    return 0;
}

int _read(int file, char *ptr, int len) {
    // Implement UART receive logic here if standard input is needed
    return 0;
}

int _write(int file, char *ptr, int len) {
    (void)file;

    for (int i = 0; i < len; i++) {
        /* only send when the debugger has enabled the ITM and stimulus port 0 */
        if ((ITM_TCR & 1UL) && (ITM_TER & 1UL)) {
            while (ITM_STIM0 == 0);                       /* wait until the port is ready */
            *(volatile uint8_t*)&ITM_STIM0 = (uint8_t)ptr[i];   /* byte write to port 0 */
        }
    }
    return len;
}
