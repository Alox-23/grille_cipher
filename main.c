#include "mat.h"
#include <time.h>

int main(){
	srand(time(NULL));

	bmat_t bmat = init_bmat(64, false);
  	cmat_t cmat = init_cmat(64, 'C');

	set_random_cmat(cmat);
	set_random_bmat(bmat);

	print_bmat(bmat);
	print_cmat(cmat);
	print_overlay(cmat, bmat);
	
	int option;

	while (1) {
		printf("\nChoose a direction:\n");
		printf("1. Left\n");
		printf("2. Right\n");
		printf("3. Randomize\n");
		printf("4. Gen key\n");
		printf("5. Read ovelay\n");
		printf("6. Exit\n");
		printf("Enter option (1 - 6): ");
		scanf("%d", &option);

		if (option == 1) {
			printf("You chose Left.\n");
			rotate_left_bmat(&bmat);
		}

		if (option == 2) {
			printf("You chose Right.\n");
			rotate_right_bmat(&bmat);
		}

		if (option == 3) {
			printf("Randomizing\n");
			set_random_cmat(cmat);
			set_random_bmat(bmat);
		}

		if (option == 4) {
			gen_random_key(&bmat);
		}
		
		if (option == 5) {
			printf("Reading\n");
			char *p = calloc(bmat.true_size, sizeof(char));
			if (!p){
				fprintf(stderr, "Failed to initalize pointer in main\n");
				exit(EXIT_FAILURE);
			}
			read_overlay(p, bmat, cmat);
			
			printf("The over lay is: %s\n", p);
			
			int c;
			while ((c = getchar()) != '\n' && c != EOF)
			    ;

			printf("Press Enter to continue...");
			getchar();
			
			free(p);
		}

		if (option == 6) {
			printf("Exiting program...\n");
			break;
		}


		if (option < 1 || option > 6) {
			printf("Invalid option. Please try again.\n");
		}
			
		print_overlay(cmat, bmat);
	}

	free_bmat(&bmat);
	free_cmat(&cmat);
	return 0;
}
