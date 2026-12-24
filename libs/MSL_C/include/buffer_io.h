// Imported from SMGCommunity/Petari (CC0), libs/MSL_C/include/buffer_io.h
#ifndef BUFFER_IO_H
#define BUFFER_IO_H

#include "file_struct.h"

void __prep_buffer(FILE *);
int __flush_buffer(FILE *, size_t *);
int __load_buffer(FILE *, size_t *, int);
int __flush_line_buffered_output_files(void);

#endif // BUFFER_IO_H