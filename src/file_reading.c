#include "../headers/file_reading.h"

void free_file_contents(struct file_contents* f) {
    free(f->bin);
    free(f);
}

void free_matrix(int32_t** matrix, uint32_t rows) {
    // First free arrays within matrix
    for (int i = 0; i < rows; i = i + 1) {
        free(matrix[i]);
    }
    free(matrix);
}

struct file_contents* init_file_contents(unsigned char* b, uint32_t s) {
    // Check input
    if (b == NULL || s <= 0) {
        return NULL;
    }

    struct file_contents* ret = malloc(sizeof(file_contents));
    if (ret == NULL) {
        return NULL;
    }

    ret->bin = b;
    ret->size = s;
    
    return ret;
}

int32_t** init_matrix(uint32_t rows, uint32_t columns) {
    // Check input
    if (rows == 0 || columns == 0) {
        return NULL;
    }

    // Initialize matrix memory
    int32_t** arr = malloc(sizeof(int32_t*)*rows);
    if (arr == NULL) {
        return NULL;
    }
    // Assign memory to each array within matrix
    for (int i = 0; i < rows; i = i + 1) {
        arr[i] = malloc(sizeof(int32_t)*columns);
        if (arr[i] == NULL) {
            free_matrix(arr, i);
            return NULL;
        }
    }

    return arr;
}

// Reference:
// https://stackoverflow.com/questions/22557064/convert-some-bytes-from-a-unsigned-char-to-int/22557229

int32_t binary_to_int(unsigned char* in, uint32_t length, uint32_t offset) {

    int32_t val = 0; // Read value
    int j = 0; // Multiplier

    for (int i = length-1; i >= 0; i = i - 1) {
        // Take last significant byte and multiply it by 8*j
        val += (in[offset+i] & 0xFF) << (8*j);
        j = j + 1;
    }

    return val;
}


// Reference
// https://stackoverflow.com/questions/2029103/correct-way-to-read-a-text-file-into-a-buffer-in-c

struct file_contents* read_binary(FILE* fp) {
    // check path isn't \0 or empty
    if (fseek(fp, 0, SEEK_END) == 0) {
        // get file length
        uint32_t bufsize = ftell(fp);
        if (bufsize == -1) {
            fclose(fp);
            return NULL;
        }
        // create buffer to store file contents
        unsigned char* read = malloc(sizeof(unsigned char) * bufsize + 1);
        if (read == NULL) {
            fclose(fp);
            return NULL;
        }
        // return to start of file
        if (fseek(fp, 0, SEEK_SET) != 0) {
            fclose(fp);
            free(read);
            return NULL;
        }
        // read file contents
        fread(read, sizeof(unsigned char), bufsize, fp);
        if (ferror(fp) != 0) {
            fclose(fp);
            free(read);
            return NULL;
        }
        // close file and return buffer
        fclose(fp);
        struct file_contents* ret = init_file_contents(read, bufsize);
        if (ret == NULL) {
            free(read);
            return NULL;
        }

        return ret;
    }

    // failed to reach file end, close file and return null
    fclose(fp);
    return NULL;
}

int32_t* get_file_infos(unsigned char* data, uint32_t length) {
    // Check inputs
    if (data == NULL || data == 0 || length == 0) {
        return NULL;
    }

    // Initialize int array of size 2
    int32_t* nodes_edges = malloc(sizeof(int32_t)*2);
    if (nodes_edges == NULL) {
        return NULL;
    }

    nodes_edges[0] = binary_to_int(data, length, 0); // Read nodes
    nodes_edges[1] = binary_to_int(data, length, length); // Read edges, offset reading by length bytes
    
    return nodes_edges;
}


int32_t** read_graph(unsigned char* data, uint32_t bytesCount) {
    // Check inputs
    if (data == NULL || data == 0 || bytesCount == 0) {
        return NULL;
    }

    // Get nodes and links count
    int32_t* nodes_edges = get_file_infos(data, bytesCount);
    int32_t** arr = init_matrix(nodes_edges[1], 3); // 5x3
    data += 8; // Offset reading by 8 bytes
    for (int i = 0; i < nodes_edges[1]; i = i + 1) {
        arr[i][0] = binary_to_int(data, bytesCount, 12*i); // Node from
        arr[i][1] = binary_to_int(data, bytesCount, 4+(12*i)); // Node to
        arr[i][2] = binary_to_int(data, bytesCount, 8+(12*i)); // Cost
    }
    free(nodes_edges);
    
    return arr;
}
