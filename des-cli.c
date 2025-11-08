/*
 *	DES (Data Encryption Standard) Command Line Utility
 *	Based on code from "Applied Cryptography" by Bruce Schneier
 *	Modernized for Windows CLI
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "crypt.h"

#define VERSION "1.0"

void print_usage(const char *progname) {
	fprintf(stderr, "DES Encryption/Decryption Utility v%s\n", VERSION);
	fprintf(stderr, "Based on code from 'Applied Cryptography' by Bruce Schneier\n\n");
	fprintf(stderr, "Usage: %s [OPTIONS] [KEY]\n\n", progname);
	fprintf(stderr, "Options:\n");
	fprintf(stderr, "  -e, --encrypt    Encrypt mode (default)\n");
	fprintf(stderr, "  -d, --decrypt    Decrypt mode\n");
	fprintf(stderr, "  -p, --printable  Use printable output format (base64-like)\n");
	fprintf(stderr, "  -i FILE          Input file (default: stdin)\n");
	fprintf(stderr, "  -o FILE          Output file (default: stdout)\n");
	fprintf(stderr, "  -k KEY           Encryption key (if not provided, will prompt)\n");
	fprintf(stderr, "  -h, --help       Show this help message\n");
	fprintf(stderr, "  -v, --version    Show version\n\n");
	fprintf(stderr, "Examples:\n");
	fprintf(stderr, "  %s -e -i plain.txt -o cipher.des -k \"mypassword\"\n", progname);
	fprintf(stderr, "  %s -d -i cipher.des -o plain.txt\n", progname);
	fprintf(stderr, "  echo \"Hello World\" | %s -e -k \"secret\" > encrypted.des\n", progname);
	fprintf(stderr, "  %s -d -k \"secret\" < encrypted.des\n\n", progname);
	fprintf(stderr, "Note: DES is considered insecure by modern standards.\n");
	fprintf(stderr, "      This implementation is for educational purposes.\n");
}

void print_version(void) {
	printf("DES CLI Utility v%s\n", VERSION);
	printf("Implementation from 'Applied Cryptography' by Bruce Schneier\n");
	printf("DES algorithm by IBM, standardized by NIST (1977)\n");
}

int main(int argc, char *argv[]) {
	int encrypt_mode = 1;  /* 1 = encrypt, 0 = decrypt */
	char *key_arg = NULL;
	char *input_file = NULL;
	char *output_file = NULL;
	FILE *input_fp = stdin;
	FILE *output_fp = stdout;
	Block key;
	Block plaintext;
	Block ciphertext;
	Block lastcipher;
	int i;

	/* Parse command line arguments */
	for (i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-e") == 0 || strcmp(argv[i], "--encrypt") == 0) {
			encrypt_mode = 1;
		}
		else if (strcmp(argv[i], "-d") == 0 || strcmp(argv[i], "--decrypt") == 0) {
			encrypt_mode = 0;
		}
		else if (strcmp(argv[i], "-p") == 0 || strcmp(argv[i], "--printable") == 0) {
			pflag = 1;
		}
		else if (strcmp(argv[i], "-i") == 0) {
			if (i + 1 < argc) {
				input_file = argv[++i];
			} else {
				fprintf(stderr, "Error: -i requires a filename\n");
				return 1;
			}
		}
		else if (strcmp(argv[i], "-o") == 0) {
			if (i + 1 < argc) {
				output_file = argv[++i];
			} else {
				fprintf(stderr, "Error: -o requires a filename\n");
				return 1;
			}
		}
		else if (strcmp(argv[i], "-k") == 0) {
			if (i + 1 < argc) {
				key_arg = argv[++i];
			} else {
				fprintf(stderr, "Error: -k requires a key\n");
				return 1;
			}
		}
		else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
			print_usage(argv[0]);
			return 0;
		}
		else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--version") == 0) {
			print_version();
			return 0;
		}
		else if (argv[i][0] == '-') {
			fprintf(stderr, "Error: Unknown option: %s\n", argv[i]);
			print_usage(argv[0]);
			return 1;
		}
		else {
			/* Treat as key if no key provided yet */
			if (key_arg == NULL) {
				key_arg = argv[i];
			}
		}
	}

	/* Open input file if specified */
	if (input_file != NULL) {
		input_fp = fopen(input_file, "rb");
		if (input_fp == NULL) {
			fprintf(stderr, "Error: Cannot open input file: %s\n", input_file);
			return 1;
		}
	}

	/* Open output file if specified */
	if (output_file != NULL) {
		output_fp = fopen(output_file, "wb");
		if (output_fp == NULL) {
			fprintf(stderr, "Error: Cannot open output file: %s\n", output_file);
			if (input_fp != stdin) fclose(input_fp);
			return 1;
		}
	}

	/* Redirect stdin/stdout if files were specified */
	if (input_fp != stdin) {
		FILE *temp = freopen(input_file, "rb", stdin);
		if (temp == NULL) {
			fprintf(stderr, "Error: Cannot redirect stdin\n");
			return 1;
		}
	}
	if (output_fp != stdout) {
		FILE *temp = freopen(output_file, "wb", stdout);
		if (temp == NULL) {
			fprintf(stderr, "Error: Cannot redirect stdout\n");
			return 1;
		}
	}

	/* Setup key */
	{
		char tempkey[128];
		char *keystring;
		
		if (key_arg != NULL) {
			keystring = key_arg;
		} else {
			keystring = getpass("Enter Key: ");
			strcpy(tempkey, keystring);
			keystring = getpass("Enter Key Again: ");
			if (strcmp(keystring, tempkey)) {
				fprintf(stderr, "Key Mistyped\n");
				return 1;
			}
			keystring = tempkey;
		}
		
		random = rand_block();
		key = key_crunch(keystring);
		
		/* Clear key from memory */
		if (key_arg == NULL) {
			memset(tempkey, 0, sizeof(tempkey));
		} else {
			memset(key_arg, 0, strlen(key_arg));
		}
		
		/* Shuffle permutation */
		for (i = 0; i < 7; i++) {
			shuffle_permutation();
			key = recrunch();
		}
	}

	/* Perform encryption or decryption */
	if (encrypt_mode) {
		/* ENCRYPT MODE */
		key_setup(&key, 0);
		ciphertext.left = 0;
		ciphertext.right = 0;
		
		while (p_source(&plaintext)) {
			plaintext.left ^= ciphertext.left;
			plaintext.right ^= ciphertext.right;
			des(&plaintext);
			ciphertext = plaintext;
			c_sink(&ciphertext);
		}
	} else {
		/* DECRYPT MODE */
		key_setup(&key, 1);
		lastcipher.left = 0;
		lastcipher.right = 0;
		
		while (c_source(&ciphertext)) {
			plaintext = ciphertext;
			des(&plaintext);
			plaintext.left ^= lastcipher.left;
			plaintext.right ^= lastcipher.right;
			lastcipher = ciphertext;
			p_sink(&plaintext);
		}
	}

	/* Flush output */
	fflush(stdout);

	/* Clean up */
	if (input_fp != stdin && input_fp != NULL) {
		fclose(input_fp);
	}
	if (output_fp != stdout && output_fp != NULL) {
		fclose(output_fp);
	}

	return 0;
}

