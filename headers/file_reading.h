#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

/*
* Structure used to store the data of a file (his content and his size)
*/
typedef struct file_contents {
    unsigned char* bin;
    uint32_t size;
} file_contents;

/*
* IN  : f (struct file_contents*), a file_contents struct

* OUT : none

* Free f->bin and f
*/
void free_file_contents(struct file_contents* f);

/*
* IN  : matrix  (uint32_t**), a matrice containing the graph
        columns (uint32_t), the number of column in the matrix
        
* OUT : none

* Free all arrays within matrix, then matrix itself
*/
void free_matrix(int32_t** matrix, uint32_t columns);

/*
* IN  : b (unsigned char*), a binary file
        s (uint32_t), the size of the file

* OUT : struct file_contents*, a pointer of a struct file_contents
        NULL, if there is no content or if the size is equal to 0 
              or if malloc fail

* Initializes new struct file_contents with bin
  and size assigned to b and s respectively, then
  returns a pointer, or NULL if malloc fails.
  /!\ Free with free_file_contents(f)
*/
struct file_contents* init_file_contents(unsigned char* b, uint32_t s);

/*
* IN  : columns (uint32_t), the number of columns
        rows    (uint32_t), the number of rows

* OUT : int32_t**, a pointeur of a matrix
        NULL, if columns or rows is equal to 0 or if malloc fail

* Initializes integer matrix of size columns x rows
  Returns NULL if any malloc call fails, and frees previously
  allocated memory in that case, or a pointer to 
  the initialized matrix if successful.
  /!\ Free with free_matrix(arr, columns)
*/
int32_t** init_matrix(uint32_t columns, uint32_t rows);

/*
* IN  : in     (unsigned char*), an array of bytes
        length (uint32_t), the number of bits to be read (multiple of 16)
        offset (uint32_t), the byte offset to start reading from (multiple of 16)

* OUT : int32_t, int equivalent of in[length:length+offset]

* Converts binary to big endian int
*/
int32_t binary_to_int(unsigned char* in, uint32_t length, uint32_t offset);

/*
* IN  : fp (FILE*)

* OUT : struct file_contents*, a pointer of a struct file_contents

* Reads the content of a file and return a file_contents struct
*/
struct file_contents* read_binary(FILE* fp);

/*
* IN  : data   (unsigned char*), the data of a file in binary
        length (uint32_t), the length of the data

* OUT : int32_t*, array of int containing number of nodes
                  at index 0 and number of links at index 1
        NULL, if one of the input is equal to NULL or 0
              or if a malloc fail

* Get the data of a file (the number of nodes and links) and read it from binary to int
*/
int32_t* get_file_infos(unsigned char* data, uint32_t length);

/*
* IN  : data       (unsigned char*), binary reading of a graph
        bytesCount (uint32_t), bytes to be read at a time (multiple of 16)
        
* OUT : int32_t**, matrix containing graph we wanted to read 

* Returns graph reading in the form of a matrix of size links x nodes
*/
int32_t** read_graph(unsigned char* data, uint32_t bytesCount);