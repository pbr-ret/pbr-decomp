// Not in the imported sources: written from the original binary.
#include ".unsorted/801C9584.hpp"

#include "buffer_io.h"
#include "cstring"
#include "file_struct.h"
#include "size_t.h"
#include "wchar_io.h"
#include "wchar_t.h"

// The original unit has exception tables, although the library is compiled without exceptions.
#pragma exceptions on

// TODO Same interface and behaviour as fread.
size_t fn_801C9584(void *ptr, size_t memb_size, size_t num_memb, FILE *file) {
    return fn_801C9588(ptr, memb_size, num_memb, file);
}

// TODO Does the work of fn_801C9584, as the counterpart of __fwrite in direct_io.c.
size_t fn_801C9588(void *ptr, size_t memb_size, size_t num_memb, FILE *file) {
    unsigned char *cur_ptr;
    size_t num_bytes, rem_bytes, bytes_read;
    int res, buff;

    if (fwide(file, 0) == 0) {
        fwide(file, -1);
    }

    rem_bytes = memb_size * num_memb;

    if (rem_bytes == 0 || file->state.error || file->mode.file == file_closed) {
        return 0;
    }

    buff = (!file->mode.binary || file->mode.buffer == 2);

    if (file->state.io_state == neutral && file->mode.io & 1) {
        file->state.io_state = reading;
        file->buffer_len = 0;
    }

    if (file->state.io_state < reading) {
        file->state.error = 1;
        file->buffer_len = 0;
        return 0;
    }

    if (file->mode.buffer & 1) {
        if (__flush_line_buffered_output_files() != 0) {
            file->state.error = 1;
            file->buffer_len = 0;
            return 0;
        }
    }

    cur_ptr = (unsigned char *)ptr;
    bytes_read = 0;

    if (rem_bytes && file->state.io_state >= rereading) {
        do {
            if (fwide(file, 0) == 1) {
                *(wchar_t *)cur_ptr = file->ungetwc_buffer[file->state.io_state - rereading];
                cur_ptr += sizeof(wchar_t);
                bytes_read += sizeof(wchar_t);
                rem_bytes -= sizeof(wchar_t);
            } else {
                *cur_ptr++ = file->unget_buffer[file->state.io_state - rereading];
                ++bytes_read;
                --rem_bytes;
            }

            file->state.io_state--;
        } while (rem_bytes && file->state.io_state >= rereading);

        if (file->state.io_state == reading) {
            file->buffer_len = file->unk;
        }
    }

    if (rem_bytes && (file->buffer_len || buff)) {
        do {
            if (file->buffer_len == 0) {
                res = __load_buffer(file, 0, 0);

                if (res != 0) {
                    if (res == 1) {
                        file->state.error = 1;
                        file->buffer_len = 0;
                    } else {
                        file->state.io_state = neutral;
                        file->state.eof = 1;
                        file->buffer_len = 0;
                    }

                    rem_bytes = 0;
                    break;
                }
            }

            num_bytes = file->buffer_len;

            if (num_bytes > rem_bytes) {
                num_bytes = rem_bytes;
            }

            memcpy(cur_ptr, file->buffer_ptr, num_bytes);
            cur_ptr += num_bytes;
            bytes_read += num_bytes;
            rem_bytes -= num_bytes;
            file->buffer_ptr += num_bytes;
            file->buffer_len -= num_bytes;
        } while (rem_bytes && buff);
    }

    if (rem_bytes && !buff) {
        unsigned char *save_buf = file->buffer;
        size_t save_size = file->buffer_size;

        file->buffer = cur_ptr;
        file->buffer_size = rem_bytes;

        res = __load_buffer(file, &num_bytes, 1);

        if (res != 0) {
            if (res == 1) {
                file->state.error = 1;
                file->buffer_len = 0;
            } else {
                file->state.io_state = neutral;
                file->state.eof = 1;
                file->buffer_len = 0;
            }
        }

        bytes_read += num_bytes;
        file->buffer = save_buf;
        file->buffer_size = save_size;
        __prep_buffer(file);
        file->buffer_len = 0;
    }

    return bytes_read / memb_size;
}
