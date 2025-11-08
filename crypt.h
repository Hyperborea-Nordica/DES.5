/*
 *	Data Encryption Standard (DES) Header File
 *	D.P.Mitchell  83/06/08
 *	Modernized for Windows CLI utility
 */

#ifndef CRYPT_H
#define CRYPT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Block structure for 64-bit blocks */
typedef struct {
	long left;
	long right;
} Block;

/* Constants */
#define SUPERSIZE	16
#define ETX		3
#define FIRST8		0
#define GETCHAR		1
#define REPEATETX	2
#define ENDTEXT		3
#define PADJUNK		4
#define PUTCHAR		1
#define FOUNDETX	2

/* Linear congruential generator macro */
#define NEXT(x)	((x * 1103515245L + 12345L) & 0x7fffffffL)

/* Function prototypes */
/* DES.C */
void des(Block *block);

/* KEYSETUP.C */
void key_setup(Block *key, int decrypting);

/* ENCRYPT.C / DECRYPT.C */
Block setup(int argc, char *argv[]);

/* SETUP.C */
Block key_crunch(char *kstring);
Block recrunch(void);
Block rand_block(void);
void shuffle_permutation(void);

/* IO.C */
int p_source(Block *output);
void p_sink(Block *input);
int c_source(Block *output);
void c_sink(Block *input);
void make_sum(Block *block);
void check_sum(Block *block);

/* ALPHA.C */
void out_alpha(int c_buffer[128]);
int in_alpha(int c_buffer[128]);

/* GETPASS.C */
char *getpass(char *prompt);

/* Global variables */
extern Block random;
extern int pflag;
extern int permutation[128];
extern int subkeys[128];
extern long s0p[], s1p[], s2p[], s3p[], s4p[], s5p[], s6p[], s7p[];
extern Block xkey[SUPERSIZE];

#endif /* CRYPT_H */

