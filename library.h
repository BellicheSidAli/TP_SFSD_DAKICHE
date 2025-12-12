#ifndef TOF_MODEL_H
#define TOF_MODEL_H

#include <stdio.h>

// maximum block capacity (in number of records)
#define MAXTAB 100
#define MAX_LNOF 100

// type of records (adapt to the using context)
typedef struct
{
  int FromStudentId; // the student that is going to rate
  int ToStudentId;   // the student that is going to be rated
  int Rating;        // the rating given
  int Timestamp;     // the time when the rating was given
} t_rec;             // in this example, a recor is just a 'long int'

// type of a data block (and therefore of buffer variables as well)
typedef struct blck
{
  t_rec tab[MAXTAB]; // array of records inside a block
  char del[MAXTAB];  // logical erase indicators ('*' erased / ' ' not erased)
  int link;          // link to the overflow zone
  int nb;            // number of records inserted in the block
} t_block;

// the file header (characteristics)
typedef struct hdr
{
  long nBlock; // number of blocks in the file (this is also the number of the last block)
  long nIns;   // number of records in the file
  long nDel;   // number of records deleted (logically) from file
} t_header;

// TOF file structure
typedef struct TOFstr
{
  FILE *f;    // C stream implementing the file
  t_header h; // the header in main memory
} t_TOF;

/* ======================================================================
 * 3. LnOF (Overflow File) STRUCTURES
 * ====================================================================== */

/**
 * T_LnOF_Block
 * Represents a data block in the LnOF file.
 */
typedef struct
{
  t_rec tab[MAX_LNOF]; // Array of records
  int nb;              // Number of records in this block
  int nextBlock;       // Pointer (index) to the next block in the chain (-1 = NIL)
} T_LnOF_Block;

/**
 * T_LnOF_Header
 * Header for the LnOF file containing metadata.
 */
typedef struct
{
  int headBlock; // Index of the first block in the chain
  int tailBlock; // Index of the last block (to allow fast insertion at the end)
  int nBlock;    // Total number of blocks used in the file
} T_LnOF_Header;

/**
 * T_LnOF
 * Represents the LnOF file in memory (File pointer + Header).
 */
typedef struct
{
  FILE *f;         // File stream pointer
  T_LnOF_Header h; // Header loaded in memory
} T_LnOF;

/**** ****************************************** ****/
/**** The functions of the abstract machine      ****/
/**** ****************************************** ****/
// open a TOF file / mode ='N' for a New file and mode ='E' for an Existing file
void TOF_open(t_TOF **F, char *fname, char mode);

// close a TOF file :
void TOF_close(t_TOF *F);

// reading data block number i into variable buf
void TOF_readBlock(t_TOF *F, long i, t_block *buf);

// writing the contents of the variable buf in data block number i
void TOF_writeBlock(t_TOF *F, long i, t_block *buf);

// header modification
void setHeader(t_TOF *F, char *hname, long val);

void LnOF_open(T_LnOF **F, char *fname, char mode);
void LnOF_close(T_LnOF *F);
void LnOF_readBlock(T_LnOF *F, long i, T_LnOF_Block *buf);
void LnOF_writeBlock(T_LnOF *F, long i, T_LnOF_Block *buf);
void setHeader_LnOF(T_LnOF *F, char *hname, long val);
long getHeader_LnOF(T_LnOF *F, char *hname);
long Alloc_bloc_LnOF(T_LnOF *F, t_rec val);

// header value
long getHeader(t_TOF *F, char *hname);
void ins(t_TOF **F, t_rec val, t_block *buf, long *block_in_MM);
long number_of_records(FILE *f);
void bulk_load(t_TOF **F, t_rec *records, long count);
int compare_records(const void *a, const void *b);
int filling_TOF(const char *txt_filename);
long binsearch(t_TOF **F, t_rec val, int *found, long *i, int *j, t_block *buf, long *block_in_MM);
long insert_n_LnOF(FILE *f_txt, long n);
void display_TOF_with_LnOF();
long updateExistingRating(T_LnOF **g, t_TOF **f, int rating, t_rec rec_to_change, t_block *buf, long *block_in_MM);
void test_update();
long list_all_friends(t_TOF **f, T_LnOF **g, t_rec **records_friends, int student_id, t_block *buf, long *block_in_MM);

#endif