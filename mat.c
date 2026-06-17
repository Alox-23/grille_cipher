#include "mat.h"

bmat_t init_bmat(size_t side_size, bool val){
	if (side_size == 0){
	        exit(EXIT_FAILURE);
		fprintf(stderr, "Invalid size_size when initializing bmat! - returned uninitialized bmat\n");
	}
	
	bmat_t mat = {};
	mat.side_size = side_size;
	mat.true_size = side_size*side_size;
	mat.rotation = 0; //no rotation to begin with
	
	mat.arr = calloc(sizeof(bool), mat.true_size);
	if (!mat.arr){
		fprintf(stderr, "Failed initializing mat.arr in init_bmat!\n");
		exit(EXIT_FAILURE);
	}

	for (int i = 0; i < mat.true_size; i++){
		mat.arr[i] = val;
	}

	printf("Initialized bmat_t!\n");
	return mat;
}

cmat_t init_cmat(size_t side_size, char val){
	if (side_size == 0){
		fprintf(stderr, "Invalid size_size when initializing cmat! - returned uninitialized cmat\n");
		exit(EXIT_FAILURE);
	}
	
	cmat_t mat = {};
	mat.side_size = side_size;
	mat.true_size = side_size*side_size;
	
	mat.arr = calloc(sizeof(char), mat.true_size);
	if (!mat.arr){
		fprintf(stderr, "Failed initializing mat.arr in init_cmat!\n");
		exit(EXIT_FAILURE);
		return (cmat_t){0};
	}

	for (int i = 0; i < mat.true_size; i++){
		mat.arr[i] = val;
	}
	
  	printf("Initialized cmat_t!\n");
	return mat;
}

void free_bmat(bmat_t *mat){
  if (!mat->arr || !mat){
    fprintf(stderr, "Invalid mat->arr or mat pointer passed to free_bmat\n");
    exit(EXIT_FAILURE);
  }

  free(mat->arr);
  mat->arr = NULL;
  printf("Freed bmat_t\n");
}

void free_cmat(cmat_t *mat){
  if (!mat->arr || !mat){
    fprintf(stderr, "Invalid mat->arr or mat pointer passed to free_cmat\n");
    exit(EXIT_FAILURE);
  }

  free(mat->arr);
  mat->arr = NULL;
  printf("Freed cmat_t\n");
}

void set_random_bmat(bmat_t bmat){
	if (!bmat.arr){
		fprintf(stderr, "Invalid mat.arr in set_random_bmat!\n");
		exit(EXIT_FAILURE);
	}

	for (int i = 0; i < bmat.true_size; i++){
		int rand_bool = rand() & 1;
		bmat.arr[i] = rand_bool;
	}
}

void set_random_cmat(cmat_t cmat){
	if (!cmat.arr){
		fprintf(stderr, "Invalid cmat.arr in set_random_cmat!\n");
		exit(EXIT_FAILURE);
	}

	for (int i = 0; i < cmat.true_size; i++){
		char rand_char = 'A' + (random() % 26);
		cmat.arr[i] = rand_char;
	}
}

void gen_random_key(bmat_t *bmat){
	if (!bmat->arr){
		fprintf(stderr, "Invalid bmat.arr passed to gen_random_key()\n");
		exit(EXIT_FAILURE);
	}
	
	if (bmat->side_size%2 != 0){
		printf("bmat.side_size is odd - aborting gen_random_key()\n");
		return;
	}

	printf("Generatig random bmat key...\n");
	
	printf("Reseting bmat rotation...\n");
	bmat->rotation = 0;

	printf("Reseting bmat array (all = true)...\n");
	for (int i = 0; i < bmat->true_size; i++){
		bmat->arr[i] = true;
	}

	int n = bmat->side_size;

	printf("Randomizing quadrant...\n");
	for (int i = 0; i < n/2; i++){
		for (int j = 0; j < n/2; j++){
			int rand_bool = rand() & 1;
			bmat->arr[i * bmat->side_size + j] = rand_bool;
			printf("value at (%d, %d) set to %d\n", i, j, rand_bool);
		}
	}
	print_bmat(*bmat);
	printf("Moving quadrant indicies...\n");
	for (int i = 0; i < n/2; i++) {
		for (int j = 0; j < n/2; j++) {
			bmat->rotation = 0;

			if (get_rotated(*bmat, i, j))
			continue;

			uint8_t chosen = rand() % 4;

			if (chosen == 0)
			continue;

			set_rotated(*bmat, i, j, true);

			bmat->rotation = chosen;
			set_rotated(*bmat, i, j, false);
		}
	}
	bmat->rotation = 0;
	printf("Done!\n");
}

void print_bmat(bmat_t mat){
	if (!mat.arr){
		fprintf(stderr, "Invalid mat.arr in print_bmat!\n");
		exit(EXIT_FAILURE);
	}

	printf("PRINTING BMAT!\n");
	printf("bmat.side_size = %d\n", mat.side_size);
	printf("bmat.true_size = %d", mat.true_size);
	
	printf("\n");
	for (int i = 0; i < mat.side_size; i++){
		for (int j = 0; j < mat.side_size; j++){
			bool val = get_rotated(mat, i, j);
			if (val) printf("██");
			else if (!val) printf("  ");
		}
		printf("\n");
	}
	
	printf("FINISHED PRINTING!\n");
}

void print_cmat(cmat_t mat){
  	if (!mat.arr){
		fprintf(stderr, "Invalid mat.arr in print_cmat!\n");
	}

	printf("PRINTING CMAT!\n");
	printf("cmat.true_size = %d", mat.true_size);
	
  	printf("\n");
  	for (int i = 0; i < mat.side_size; i++){
		for (int j = 0; j < mat.side_size; j++){
			char val = mat.arr[i * mat.side_size + j];
			printf(" %c", val);
    		}
		printf("\n");
	}
	
	printf("FINISHED PRINTING!\n");
}

void print_overlay(cmat_t cmat, bmat_t bmat){
	if (!bmat.arr || !cmat.arr){
		fprintf(stderr, "Invalid cmat.arr or bmat.arr in print_overlay\n");
		exit(EXIT_FAILURE);
	}
	if (cmat.side_size != bmat.side_size){
		fprintf(stderr, "Matrix sized are not the same in print_overlay\n");
		exit(EXIT_FAILURE);
	}

	printf("PRINTING OVERLAY\n");

	printf("bmat.rotation = %d", bmat.rotation);
	
	printf("\n"); 
	for (int i = 0; i < cmat.side_size; i++){
		for (int j = 0; j < cmat.side_size; j++){
			char val_c = cmat.arr[i * cmat.side_size + j];
			bool val_b = get_rotated(bmat, i, j);
			if (val_b) printf("██");
			else printf(" %c", val_c);
		}
		printf("\n");
	}
}

bool get_rotated(bmat_t mat, int i, int j){
	if (!mat.arr) {
		fprintf(stderr, "Invalid bmat.arr in get_rotated\n");
		exit(EXIT_FAILURE);
	}

	int new_i = 0;
	int new_j = 0;

	rotate_index(mat.side_size, mat.rotation, i, j, &new_i, &new_j);

	return mat.arr[new_i * mat.side_size + new_j];
}

void set_rotated(bmat_t mat, int i, int j, bool val){
	if (!mat.arr) {
		fprintf(stderr, "Invalid bmat.arr in set_rotated\n");
		exit(EXIT_FAILURE);
	}

	int new_i = 0;
	int new_j = 0;

	rotate_index(mat.side_size, mat.rotation, i, j, &new_i, &new_j);

	mat.arr[new_i * mat.side_size + new_j] = val;
}

void rotate_index(size_t n, uint8_t rotation, int i, int j, int *new_i, int *new_j){
	switch (rotation)
	{
		case 1: // 90°
			*new_i = j;
			*new_j = n - 1 - i;
			break;

		case 2: // 180°
			*new_i = n - 1 - i;
			*new_j = n - 1 - j;
			break;

		case 3: // 270°
			*new_i = n - 1 - j;
			*new_j = i;
			break;

		case 0: // 0° same as 360°
			*new_i = i;
			*new_j = j;
			break;

		default:
			fprintf(stderr, "Rotation must be 1..4 in rotate_index\n");
			exit(EXIT_FAILURE);
	}
}

void rotate_left_bmat(bmat_t *mat){
	if (!mat->arr || !mat){
		fprintf(stderr, "Invalid mat->arr or mat pointer passed to free_bmat\n");
		exit(EXIT_FAILURE);
	}
	if ( mat->rotation == 3) mat->rotation = 0;
	else mat->rotation++;
}

void rotate_right_bmat(bmat_t *mat){
	if (!mat->arr || !mat){
		fprintf(stderr, "Invalid mat->arr or mat pointer passed to free_bmat\n");
		exit(EXIT_FAILURE);
	}
	if ( mat->rotation == 0) mat->rotation = 3;
	else mat->rotation--;
}

void read_overlay(char* p, bmat_t bmat, cmat_t cmat){
	if (!p){
		fprintf(stderr, "Invalid pointer passed in read_overlay\n");
		exit(EXIT_FAILURE);
	}
	
	if (!bmat.arr){
		fprintf(stderr, "Invalid bmat.arr pointer in read_overlay\n");
		exit(EXIT_FAILURE);
	}
	
	if (!cmat.arr){
		fprintf(stderr, "Invalid cmat.arr pointer in read_overlay\n");
		exit(EXIT_FAILURE);
	}
	
	if (cmat.true_size != bmat.true_size){
		fprintf(stderr, "bmat.true_size and cmat.true_size are NOT equal in read_overlay\n");
		exit(EXIT_FAILURE);
	}
	
	int k = 0;
	
	for (int i = 0; i < bmat.side_size; i++){
		for (int j = 0; j < bmat.side_size; j++){
			if (get_rotated(bmat, i, j)) continue;
			p[k++] = cmat.arr[i * bmat.side_size + j];
		}	
	}
}

