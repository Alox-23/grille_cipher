#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

typedef struct {
	bool* arr;
	size_t side_size;
	size_t true_size;
	uint8_t rotation;
} bmat_t;

typedef struct {
	char* arr;
	size_t side_size;
	size_t true_size;
} cmat_t;

bmat_t init_bmat(size_t side_size, bool val);
cmat_t init_cmat(size_t side_size, char val);

void free_bmat(bmat_t *mat);
void free_cmat(cmat_t *mat);

void set_random_bmat(bmat_t bmat);
void set_random_cmat(cmat_t cmat);
void gen_random_key(bmat_t *bmat);

void print_bmat(bmat_t mat);
void print_cmat(cmat_t mat);
void print_overlay(cmat_t cmat, bmat_t bmat);

bool get_rotated(bmat_t mat, int i, int j);
void set_rotated(bmat_t mat, int i, int j, bool val);
void rotate_index(size_t n, uint8_t rotation, int i, int j, int *new_i, int *new_j);

void rotate_right_bmat(bmat_t *mat);
void rotate_left_bmat(bmat_t *mat);
void read_overlay(char* p, bmat_t bmat, cmat_t cmat);

void encrypt_msg(char* msg, bmat_t key);
void decrypt_msg(char* msg, bmat_t key);
