#include "library.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void TOF_open(t_TOF **F, char *fname, char mode)
{
  *F = malloc(sizeof(t_TOF));
  if (mode == 'E' || mode == 'e')
  {
    // openning an existing TOF file ...
    (*F)->f = fopen(fname, "rb+");
    if ((*F)->f == NULL)
    {
      perror("TOF_open");
      exit(EXIT_FAILURE);
    }
    // loading header part in main memory (in (*F)->h)
    fread(&((*F)->h), sizeof(t_header), 1, (*F)->f);
  }
  else
  { // mode == 'N' || mode == 'n'
    // creating a new TOF file ...
    (*F)->f = fopen(fname, "wb+");
    if ((*F)->f == NULL)
    {
      perror("TOF_open");
      exit(EXIT_FAILURE);
    }
    // initializing the header part in main memory (in (*)->h)
    (*F)->h.nBlock = 0;
    (*F)->h.nIns = 0;
    (*F)->h.nDel = 0;
    fwrite(&((*F)->h), sizeof(t_header), 1, (*F)->f);
  }
}
// close a TOF file :
// the header is first saved at the beginning of the file and the t_TOF variable
// is freed
void TOF_close(t_TOF *F)
{
  // saving header part in secondary memory (at the begining of the stream F->f)
  fseek(F->f, 0L, SEEK_SET);
  fwrite(&F->h, sizeof(t_header), 1, F->f);
  fclose(F->f);
  free(F);
}

// reading data block number i into variable buf
void TOF_readBlock(t_TOF *F, long i, t_block *buf)
{
  fseek(F->f, sizeof(t_header) + (i - 1) * sizeof(t_block), SEEK_SET);
  fread(buf, sizeof(t_block), 1, F->f);
}

// writing the contents of the variable buf in data block number i
void TOF_writeBlock(t_TOF *F, long i, t_block *buf)
{
  fseek(F->f, sizeof(t_header) + (i - 1) * sizeof(t_block), SEEK_SET);
  fwrite(buf, sizeof(t_block), 1, F->f);
}

// header modification
void setHeader(t_TOF *F, char *hname, long val)
{
  if (strcmp(hname, "nBlock") == 0)
  {
    F->h.nBlock = val;
    return;
  }
  if (strcmp(hname, "nIns") == 0)
  {
    F->h.nIns = val;
    return;
  }
  if (strcmp(hname, "nDel") == 0)
  {
    F->h.nDel = val;
    return;
  }
  fprintf(stderr, "setHeader : Unknown headerName: \"%s\"\n", hname);
}

// header value
long getHeader(t_TOF *F, char *hname)
{
  if (strcmp(hname, "nBlock") == 0)
    return F->h.nBlock;
  if (strcmp(hname, "nIns") == 0)
    return F->h.nIns;
  if (strcmp(hname, "nDel") == 0)
    return F->h.nDel;
  fprintf(stderr, "getHeader : Unknown headerName: \"%s\"\n", hname);
  return 0;
}
void LnOF_open(T_LnOF **F, char *fname, char mode)
{
  *F = malloc(sizeof(T_LnOF));
  if (mode == 'E' || mode == 'e')
  {
    // openning an existing TOF file ...
    (*F)->f = fopen(fname, "rb+");
    if ((*F)->f == NULL)
    {
      perror("LnOF_open");
      exit(EXIT_FAILURE);
    }
    // loading header part in main memory (in (*F)->h)
    fread(&((*F)->h), sizeof(T_LnOF_Header), 1, (*F)->f);
  }
  else
  { // mode == 'N' || mode == 'n'
    // creating a new LnOF file ...
    (*F)->f = fopen(fname, "wb+");
    if ((*F)->f == NULL)
    {
      perror("LnOF_open");
      exit(EXIT_FAILURE);
    }
    // initializing the header part in main memory (in (*)->h)
    (*F)->h.nBlock = 0;
    (*F)->h.headBlock = -1;
    (*F)->h.tailBlock = -1;
    fwrite(&((*F)->h), sizeof(T_LnOF_Header), 1, (*F)->f);
  }
}

void LnOF_close(T_LnOF *F)
{
  // saving header part in secondary memory (at the begining of the stream F->f)
  fseek(F->f, 0L, SEEK_SET);
  fwrite(&F->h, sizeof(T_LnOF_Header), 1, F->f);
  fclose(F->f);
  free(F);
}
void LnOF_readBlock(T_LnOF *F, long i, T_LnOF_Block *buf)
{
  fseek(F->f, sizeof(T_LnOF_Header) + (i - 1) * sizeof(T_LnOF_Block), SEEK_SET);
  fread(buf, sizeof(T_LnOF_Block), 1, F->f);
}
void LnOF_writeBlock(T_LnOF *F, long i, T_LnOF_Block *buf)
{
  fseek(F->f, sizeof(T_LnOF_Header) + (i - 1) * sizeof(T_LnOF_Block), SEEK_SET);
  fwrite(buf, sizeof(T_LnOF_Block), 1, F->f);
}
// header modification
void setHeader_LnOF(T_LnOF *F, char *hname, long val)
{
  if (strcmp(hname, "nBlock") == 0)
  {
    F->h.nBlock = val;
    return;
  }
  if (strcmp(hname, "headBlock") == 0)
  {
    F->h.headBlock = val;
    return;
  }
  if (strcmp(hname, "tailBlock") == 0)
  {
    F->h.tailBlock = val;
    return;
  }
  fprintf(stderr, "setHeader : Unknown headerName: \"%s\"\n", hname);
}
long getHeader_LnOF(T_LnOF *F, char *hname)
{
  if (strcmp(hname, "nBlock") == 0)
    return F->h.nBlock;
  if (strcmp(hname, "headBlock") == 0)
    return F->h.headBlock;
  if (strcmp(hname, "tailBlock") == 0)
    return F->h.tailBlock;
  fprintf(stderr, "getHeader : Unknown headerName: \"%s\"\n", hname);
  return 0;
}
long Alloc_bloc_LnOF(T_LnOF *F, t_rec val)
{
  T_LnOF_Block buf2;

  // CRITICAL: Initialize EVERYTHING
  memset(&buf2, 0, sizeof(T_LnOF_Block)); // Clear all garbage

  buf2.tab[0] = val;
  buf2.nb = 1;
  buf2.nextBlock = -1;

  setHeader_LnOF(F, "nBlock", getHeader_LnOF(F, "nBlock") + 1);
  LnOF_writeBlock(F, getHeader_LnOF(F, "nBlock"), &buf2);

  return getHeader_LnOF(F, "nBlock");
}
long binsearch(t_TOF **F, t_rec val, int *found, long *i, int *j, t_block *buf, long *block_in_MM)
{
  long low = 1, up = getHeader(*F, "nBlock");
  *found = 0;
  long counter = 0;

  while (low <= up)
  {
    *i = (low + up) / 2;
    TOF_readBlock(*F, *i, buf);
    counter++;
    *block_in_MM = *i;

    t_rec first = buf->tab[0];
    t_rec last = buf->tab[buf->nb - 1];

    // Compare for block-level positioning
    if (val.FromStudentId < first.FromStudentId ||
        (val.FromStudentId == first.FromStudentId && val.ToStudentId < first.ToStudentId) ||
        (val.FromStudentId == first.FromStudentId && val.ToStudentId == first.ToStudentId && val.Timestamp < first.Timestamp))
    {
      up = *i - 1;
    }
    else if (val.FromStudentId > last.FromStudentId ||
             (val.FromStudentId == last.FromStudentId && val.ToStudentId > last.ToStudentId) ||
             (val.FromStudentId == last.FromStudentId && val.ToStudentId == last.ToStudentId && val.Timestamp > last.Timestamp))
    {
      low = *i + 1;
    }
    else
    {
      // Record may be inside this block
      int inf = 0, sup = buf->nb - 1;
      while (inf <= sup)
      {
        *j = (inf + sup) / 2;
        t_rec r = buf->tab[*j];

        // CRITICAL: Compare ALL fields including Timestamp
        if (val.FromStudentId == r.FromStudentId &&
            val.ToStudentId == r.ToStudentId &&
            val.Timestamp == r.Timestamp)
        {
          *found = 1;
          return counter; // Exact match found
        }
        // Sort by (FromStudentId, ToStudentId, Timestamp)
        else if (val.FromStudentId < r.FromStudentId ||
                 (val.FromStudentId == r.FromStudentId && val.ToStudentId < r.ToStudentId) ||
                 (val.FromStudentId == r.FromStudentId && val.ToStudentId == r.ToStudentId && val.Timestamp < r.Timestamp))
        {
          sup = *j - 1;
        }
        else
        {
          inf = *j + 1;
        }
      }
      *j = inf; // Position to insert if not found
      return counter;
    }
  }

  // Block not found, insert at low
  *i = low;
  *j = 0;
  return counter;
}

void ins(t_TOF **F, t_rec val, t_block *buf, long *block_in_MM)
{
  long i, SearchCost, InsCost;
  int found, j;
  t_rec temp;

  // locate the address (i,j) where to insert the new record
  SearchCost = binsearch(F, val, &found, &i, &j, buf, block_in_MM);

  // read block i (if necessary)
  if (i != *block_in_MM)
    TOF_readBlock(*F, i, buf);

  printf("Search cost: %ld reads.\n", SearchCost);

  // If the record already exists, we still insert a new one (different timestamp)
  // but we position it **after all matching (From, To)**
  if (found)
  {
    // Move j to the position after the last matching FromStudentId/ToStudentId
    while (j < buf->nb &&
           buf->tab[j].FromStudentId == val.FromStudentId &&
           buf->tab[j].ToStudentId == val.ToStudentId)
    {
      j++;
    }
  }

  InsCost = 0;

  int stop = 0;

  while (!stop)
  {
    // If there is room in the current block
    if (buf->nb < MAXTAB)
    {
      // Shift records to the right to make space at position j
      for (int k = buf->nb; k > j; k--)
      {
        buf->tab[k] = buf->tab[k - 1];
        buf->del[k] = buf->del[k - 1];
      }

      buf->tab[j] = val;
      buf->del[j] = ' ';
      buf->nb++;

      TOF_writeBlock(*F, i, buf);
      InsCost++;
      stop = 1; // insertion done
    }
    else
    {
      // Current block is full, write it
      TOF_writeBlock(*F, i, buf);
      InsCost++;

      i++;   // move to next block
      j = 0; // start at beginning of next block

      if (i <= getHeader(*F, "nBlock"))
      {
        TOF_readBlock(*F, i, buf);
        InsCost++;
      }
      else
      {
        // End of file, create a new block
        buf->tab[0] = val;
        buf->del[0] = ' ';
        buf->nb = 1;
        TOF_writeBlock(*F, i, buf);
        InsCost++;
        setHeader(*F, "nBlock", getHeader(*F, "nBlock") + 1);
        stop = 1;
      }
    }
  }

  // Update total insertions
  setHeader(*F, "nIns", getHeader(*F, "nIns") + 1);

  printf("Insertion done. Inter-block writes: %d\n", InsCost);
}

// Comparison function for qsort
int compare_records(const void *a, const void *b)
{
  t_rec *rec_a = (t_rec *)a;
  t_rec *rec_b = (t_rec *)b;

  if (rec_a->FromStudentId < rec_b->FromStudentId)
    return -1;
  if (rec_a->FromStudentId > rec_b->FromStudentId)
    return 1;

  if (rec_a->ToStudentId < rec_b->ToStudentId)
    return -1;
  if (rec_a->ToStudentId > rec_b->ToStudentId)
    return 1;

  // IMPORTANT: Sort by Timestamp too!
  if (rec_a->Timestamp > rec_b->Timestamp)
    return -1;
  if (rec_a->Timestamp < rec_b->Timestamp)
    return 1;

  return 0;
}

void bulk_load(t_TOF **F, t_rec *records, long count)
{
  t_block current_block;
  long block_num = 1;
  int pos = 0;

  // CRITICAL: Initialize the entire block to zeros
  memset(&current_block, 0, sizeof(t_block));
  current_block.nb = 0;
  current_block.link = -1; // IMPORTANT: Initialize link!

  printf("Starting bulk load of %ld records...\n", count);

  for (long i = 0; i < count; i++)
  {
    current_block.tab[pos] = records[i];
    current_block.del[pos] = ' ';
    current_block.nb++;
    pos++;

    if (pos >= 0.75 * MAXTAB)
    {
      TOF_writeBlock(*F, block_num, &current_block);
      block_num++;
      pos = 0;

      // CRITICAL: Re-initialize for next block
      memset(&current_block, 0, sizeof(t_block));
      current_block.nb = 0;
      current_block.link = -1;

      if (block_num % 100 == 0)
      {
        printf("Written %ld blocks...\n", block_num - 1);
      }
    }
  }

  if (current_block.nb > 0)
  {
    TOF_writeBlock(*F, block_num, &current_block);
    block_num++;
  }

  setHeader(*F, "nBlock", block_num - 1);
  setHeader(*F, "nIns", count);
  setHeader(*F, "nDel", 0);

  printf("Bulk load complete! %ld blocks written.\n", block_num - 1);
}

long number_of_records(FILE *f)
{
  long total_lines = 0;
  int c;
  // Read every character until End Of File
  while ((c = fgetc(f)) != EOF)
  {
    if (c == '\n')
      total_lines++;
  }
  return total_lines;
}

int filling_TOF(const char *txt_filename)
{
  t_block buf_local;
  t_TOF *F = NULL;
  FILE *f_txt = fopen(txt_filename, "r");
  if (f_txt == NULL)
  {
    printf("Error opening text file %s\n", txt_filename);
    return 1;
  }

  // Create a new TOF file (or change to 'E' if you want to open)
  TOF_open(&F, "TOF_file.bin", 'N');

  if (F == NULL)
  {
    printf("Error opening/creating TOF file\n");
    fclose(f_txt);
    return 1;
  }

  // Count total records
  long total_records = number_of_records(f_txt);
  long records_to_load = total_records / 2;

  printf("Total records in file: %ld\n", total_records);
  printf("Records to load: %ld\n\n", records_to_load);

  t_rec *records = malloc(records_to_load * sizeof(t_rec));
  if (records == NULL)
  {
    printf("Memory allocation failed\n");
    fclose(f_txt);
    TOF_close(F);
    return 1;
  }

  // Read records_to_load records
  rewind(f_txt);
  printf("Reading %ld records from file...\n", records_to_load);
  for (long i = 0; i < records_to_load; i++)
  {
    if (fscanf(f_txt, "%d %d %d %d", &records[i].FromStudentId,
               &records[i].ToStudentId, &records[i].Rating,
               &records[i].Timestamp) != 4)
    {
      // handle parse error / EOF
      records_to_load = i;
      break;
    }
  }
  fclose(f_txt);
  printf("Reading complete! (%ld records actually read)\n\n", records_to_load);

  // Sort records
  printf("Sorting records...\n");
  qsort(records, records_to_load, sizeof(t_rec), compare_records);
  printf("Sorting complete!\n\n");

  // Bulk load into TOF file
  bulk_load(&F, records, records_to_load);

  free(records);

  // Print first N records to verify
  printf("\n=== FIRST 150 RECORDS IN TOF FILE ===\n");
  int count = 0;
  t_block buf;
  for (int i = 1; i <= getHeader(F, "nBlock") && count < 150; i++)
  {
    TOF_readBlock(F, i, &buf);
    for (int j = 0; j < buf.nb && count < 150; j++)
    {
      printf("%d %d %d %d\n", buf.tab[j].FromStudentId, buf.tab[j].ToStudentId,
             buf.tab[j].Rating, buf.tab[j].Timestamp);
      count++;
    }
  }

  printf("\n=== TOF FILE STATISTICS ===\n");
  printf("Total blocks: %ld\n", getHeader(F, "nBlock"));
  printf("Total insertions: %ld\n", getHeader(F, "nIns"));
  printf("Total deletions: %ld\n", getHeader(F, "nDel"));

  TOF_close(F);
  return 0;
}
long insert_n_LnOF(FILE *f_txt, long n)
{
  t_TOF *f = NULL;
  T_LnOF *g = NULL;
  t_block buf;
  T_LnOF_Block buf2;
  long block_in_MM = 0;
  int found;
  long block_num;
  int pos;

  TOF_open(&f, "TOF_file.bin", 'E');
  LnOF_open(&g, "LnOF_file.bin", 'N');

  if (f == NULL || g == NULL)
  {
    printf("Error opening files\n");
    if (f)
      TOF_close(f);
    if (g)
      LnOF_close(g);
    return 0;
  }

  if (f_txt == NULL)
  {
    printf("Error: text file is NULL\n");
    TOF_close(f);
    LnOF_close(g);
    return 0;
  }

  printf("Reading %ld records for insertion...\n", n);

  long inserted = 0;
  long skipped_duplicates = 0;
  long overflow_insertions = 0;
  t_rec record;

  for (long i = 0; i < n; i++)
  {
    if (fscanf(f_txt, "%d %d %d %d", &record.FromStudentId,
               &record.ToStudentId, &record.Rating,
               &record.Timestamp) != 4)
    {
      printf("Reached end of file after %ld records\n", i);
      break;
    }

    binsearch(&f, record, &found, &block_num, &pos, &buf, &block_in_MM);

    if (!found || (found && buf.del[pos] == '*'))
    {
      if (block_num != block_in_MM)
      {
        TOF_readBlock(f, block_num, &buf);
        block_in_MM = block_num;
      }

      if (buf.nb < MAXTAB)
      {
        for (int j = buf.nb; j > pos; j--)
        {
          buf.tab[j] = buf.tab[j - 1];
          buf.del[j] = buf.del[j - 1];
        }

        buf.tab[pos] = record;
        buf.del[pos] = ' ';
        buf.nb++;

        TOF_writeBlock(f, block_num, &buf);
        setHeader(f, "nIns", getHeader(f, "nIns") + 1);
        inserted++;

        if (inserted % 1000 == 0)
        {
          printf("Inserted %ld records...\n", inserted);
        }
      }
      else
      {
        // Block is full - use overflow
        overflow_insertions++;

        if (buf.link == -1)
        {
          long new_block = Alloc_bloc_LnOF(g, record);
          buf.link = new_block;
          TOF_writeBlock(f, block_num, &buf);
          setHeader(f, "nIns", getHeader(f, "nIns") + 1);
          inserted++;

          printf("Created overflow LnOF block %ld for TOF block %ld\n",
                 new_block, block_num);
        }
        else
        {
          long lnof_block = buf.link;
          int inserted_in_chain = 0;

          while (lnof_block != -1 && !inserted_in_chain)
          {
            LnOF_readBlock(g, lnof_block, &buf2);

            if (buf2.nb < MAX_LNOF)
            {
              buf2.tab[buf2.nb] = record;
              buf2.nb++;
              LnOF_writeBlock(g, lnof_block, &buf2);
              setHeader(f, "nIns", getHeader(f, "nIns") + 1);
              inserted++;
              inserted_in_chain = 1;
            }
            else
            {
              long prev_block = lnof_block;
              lnof_block = buf2.nextBlock;

              if (lnof_block == -1)
              {
                long new_block = Alloc_bloc_LnOF(g, record);
                buf2.nextBlock = new_block;
                LnOF_writeBlock(g, prev_block, &buf2);
                setHeader(f, "nIns", getHeader(f, "nIns") + 1);
                inserted++;
                inserted_in_chain = 1;

                printf("Extended LnOF chain with block %ld\n", new_block);
              }
            }
          }
        }
      }
    }
    else
    {
      skipped_duplicates++;
    }
  }

  printf("\n=== INSERTION SUMMARY ===\n");
  printf("Total inserted: %ld\n", inserted);
  printf("Overflow insertions: %ld\n", overflow_insertions);
  printf("Duplicates skipped: %ld\n", skipped_duplicates);

  TOF_close(f);
  LnOF_close(g);

  return inserted;
}

void display_TOF_with_LnOF()
{
  t_TOF *f = NULL;
  T_LnOF *g = NULL;
  t_block buf;
  T_LnOF_Block buf_lnof;

  TOF_open(&f, "TOF_file.bin", 'E');
  LnOF_open(&g, "LnOF_file.bin", 'E');

  if (f == NULL || g == NULL)
  {
    printf("Error opening files\n");
    if (f)
      TOF_close(f);
    if (g)
      LnOF_close(g);
    return;
  }

  printf("\n========================================\n");
  printf("   TOF FILE WITH OVERFLOW (LnOF) ZONES\n");
  printf("========================================\n\n");

  long total_blocks = getHeader(f, "nBlock");
  long total_lnof_blocks = getHeader_LnOF(g, "nBlock");
  long blocks_with_overflow = 0;

  printf("Total TOF Blocks: %ld\n", total_blocks);
  printf("Total LnOF Blocks: %ld\n\n", total_lnof_blocks);

  // Show first 5 blocks in detail
  for (long i = 1; i <= (total_blocks < 5 ? total_blocks : 5); i++)
  {
    TOF_readBlock(f, i, &buf);

    // VALIDATE buffer
    if (buf.nb < 0 || buf.nb > MAXTAB)
    {
      printf("ERROR: Block %ld has corrupted nb=%d\n", i, buf.nb);
      continue;
    }

    printf("+======================================+\n");
    printf("| TOF BLOCK #%-3ld (Records: %d/%d)     |\n", i, buf.nb, MAXTAB);
    printf("| Link: %-5d                           |\n", buf.link);
    printf("+--------------------------------------+\n");

    for (int j = 0; j < buf.nb && j < 5; j++)
    {
      printf("| From: %-5d To: %-5d R:%-2d T:%-9d |\n",
             buf.tab[j].FromStudentId, buf.tab[j].ToStudentId,
             buf.tab[j].Rating, buf.tab[j].Timestamp);
    }

    if (buf.nb > 5)
    {
      printf("| ... (%d more records)                |\n", buf.nb - 5);
    }

    if (buf.link != -1 && buf.link > 0 && buf.link <= total_lnof_blocks)
    {
      blocks_with_overflow++;
      printf("+--------------------------------------+\n");
      printf("|   >> OVERFLOW CHAIN (LnOF)           |\n");
      printf("+======================================+\n");

      long lnof_block = buf.link;
      int chain_pos = 1;
      int safety = 0;

      while (lnof_block != -1 && lnof_block <= total_lnof_blocks && safety < 100)
      {
        LnOF_readBlock(g, lnof_block, &buf_lnof);

        if (buf_lnof.nb < 0 || buf_lnof.nb > MAX_LNOF)
        {
          printf("  ERROR: LnOF block %ld corrupted (nb=%d)\n",
                 lnof_block, buf_lnof.nb);
          break;
        }

        printf("  +====================================+\n");
        printf("  | LnOF #%-4ld Chain: %-3d Recs: %-3d  |\n",
               lnof_block, chain_pos, buf_lnof.nb);
        printf("  +------------------------------------+\n");

        for (int k = 0; k < buf_lnof.nb && k < 3; k++)
        {
          printf("  | From: %-5d To: %-5d R:%-2d T:%-9d|\n",
                 buf_lnof.tab[k].FromStudentId, buf_lnof.tab[k].ToStudentId,
                 buf_lnof.tab[k].Rating, buf_lnof.tab[k].Timestamp);
        }

        if (buf_lnof.nb > 3)
        {
          printf("  | ... (%d more)                       |\n", buf_lnof.nb - 3);
        }

        if (buf_lnof.nextBlock != -1)
        {
          printf("  |   >> Next in chain                  |\n");
        }

        printf("  +====================================+\n");

        lnof_block = buf_lnof.nextBlock;
        chain_pos++;
        safety++;
      }
    }
    else
    {
      printf("+======================================+\n");
    }

    printf("\n");
  }

  printf("========================================\n");
  printf("FINAL STATISTICS:\n");
  printf("========================================\n");
  printf("Total TOF Blocks:        %ld\n", total_blocks);
  printf("Blocks with overflow:    %ld\n", blocks_with_overflow);
  printf("Total LnOF Blocks:       %ld\n", total_lnof_blocks);
  printf("Total Records:           %ld\n", getHeader(f, "nIns"));
  printf("========================================\n\n");

  TOF_close(f);
  LnOF_close(g);
}

long updateExistingRating(T_LnOF **g, t_TOF **f, int rating, t_rec rec_to_change, t_block *buf, long *block_in_MM)
{
  int found;
  long i;
  int j;
  T_LnOF_Block buf_lnof;
  binsearch(f, rec_to_change, &found, &i, &j, buf, block_in_MM);
  if (found)
  {
    // FIXED: Ensure block is loaded
    if (i != *block_in_MM)
    {
      TOF_readBlock(*f, i, buf);
      *block_in_MM = i;
    }
    // Record found, update the rating
    t_rec *rec = &buf->tab[j];
    rec->Rating = rating;

    // Write back the updated block
    TOF_writeBlock(*f, i, buf);

    printf("Updated record: FromStudentId=%d, ToStudentId=%d, New Rating=%d\n",
           rec->FromStudentId, rec->ToStudentId, rec->Rating);

    return 1; // Update successful
  }
  else
  {
    if (i != *block_in_MM)
    {
      TOF_readBlock(*f, i, buf);
      *block_in_MM = i;
    }
    long lnof_block = buf->link;
    if (buf->link == -1)
    {
      printf("Record not found: FromStudentId=%d, ToStudentId=%d, Timestamp=%d\n",
             rec_to_change.FromStudentId, rec_to_change.ToStudentId,
             rec_to_change.Timestamp);
      return 0; // No overflow, record doesn't exist
    }
    LnOF_readBlock(*g, lnof_block, &buf_lnof);
    while (lnof_block != -1)
    {
      for (int k = 0; k < buf_lnof.nb; k++)
      {
        if (buf_lnof.tab[k].FromStudentId == rec_to_change.FromStudentId &&
            buf_lnof.tab[k].ToStudentId == rec_to_change.ToStudentId && buf_lnof.tab[k].Timestamp == rec_to_change.Timestamp)
        {
          // Record found in LnOF, update the rating
          buf_lnof.tab[k].Rating = rating;

          // Write back the updated LnOF block
          LnOF_writeBlock(*g, lnof_block, &buf_lnof);

          printf("Updated record in LnOF: FromStudentId=%d, ToStudentId=%d, New Rating=%d\n",
                 buf_lnof.tab[k].FromStudentId, buf_lnof.tab[k].ToStudentId, buf_lnof.tab[k].Rating);

          return 1; // Update successful
        }
      }
      lnof_block = buf_lnof.nextBlock;
      if (lnof_block != -1)
      {
        LnOF_readBlock(*g, lnof_block, &buf_lnof);
      }
    }
  }
  return 0;
}
void test_update()
{
  t_TOF *f = NULL;
  T_LnOF *g = NULL;
  t_block buf;
  long block_in_MM = -1;

  TOF_open(&f, "TOF_file.bin", 'E');
  LnOF_open(&g, "LnOF_file.bin", 'E');

  // Example: Update rating for student 1 -> 3 at timestamp 920588400
  t_rec rec_to_update;
  rec_to_update.FromStudentId = 1;
  rec_to_update.ToStudentId = 3;
  rec_to_update.Timestamp = 920588400;

  long result = updateExistingRating(&g, &f, 5, rec_to_update, &buf, &block_in_MM);

  if (result)
  {
    printf("Rating updated successfully!\n");
  }
  else
  {
    printf("Failed to update rating.\n");
  }

  TOF_close(f);
  LnOF_close(g);
}

long list_all_friends(t_TOF **f, T_LnOF **g, t_rec **records_friends, int student_id, t_block *buf, long *block_in_MM)
{
  T_LnOF_Block buf_lnof;
  if (!records_friends)
  {
    printf("Memory allocation failed\n");
    return -1;
  }

  long total_friends = 0;
  long total_blocks = getHeader(*f, "nBlock");

  // Binary search for approximate starting position
  t_rec search_key = {student_id, 0, 0, 0};
  int found;
  long block_num;
  int pos;
  binsearch(f, search_key, &found, &block_num, &pos, buf, block_in_MM);

  // Validate block_num
  if (block_num < 1)
    block_num = 1;
  if (block_num > total_blocks)
    block_num = total_blocks;

  // Scan backwards to find true start
  long start_block = block_num;
  while (start_block > 1)
  {
    TOF_readBlock(*f, start_block - 1, buf);

    int found_in_prev = 0;
    for (int j = 0; j < buf->nb; j++)
    {
      if (buf->tab[j].FromStudentId == student_id)
      {
        found_in_prev = 1;
        break;
      }
      else if (buf->tab[j].FromStudentId > student_id)
      {
        break;
      }
    }

    // ALSO check overflow when scanning backwards
    if (!found_in_prev && buf->link != -1)
    {
      long lnof_block = buf->link;
      while (lnof_block != -1)
      {
        LnOF_readBlock(*g, lnof_block, &buf_lnof);
        for (int k = 0; k < buf_lnof.nb; k++)
        {
          if (buf_lnof.tab[k].FromStudentId == student_id)
          {
            found_in_prev = 1;
            break;
          }
        }
        if (found_in_prev)
          break;
        lnof_block = buf_lnof.nextBlock;
      }
    }

    if (found_in_prev)
      start_block--;
    else
      break;
  }

  // Now scan forward from start_block
  for (long i = start_block; i <= total_blocks; i++)
  {
    TOF_readBlock(*f, i, buf);
    *block_in_MM = i;

    int stop_scanning = 0;

    // Check main block
    for (int j = 0; j < buf->nb; j++)
    {
      if (buf->tab[j].FromStudentId == student_id && buf->del[j] != '*')
      {
        // ✅ ONLY count as friend if rating > 0
        if (buf->tab[j].Rating > 0)
        {
          (*records_friends)[total_friends++] = buf->tab[j];
        }
      }
      else if (buf->tab[j].FromStudentId > student_id)
      {
        stop_scanning = 1;
        break;
      }
    }

    // ALWAYS check overflow chains
    if (buf->link != -1)
    {
      long lnof_block = buf->link;
      while (lnof_block != -1)
      {
        LnOF_readBlock(*g, lnof_block, &buf_lnof);
        for (int k = 0; k < buf_lnof.nb; k++)
        {
          if (buf_lnof.tab[k].FromStudentId == student_id)
          {
            // ✅ ONLY count as friend if rating > 0
            if (buf_lnof.tab[k].Rating > 0)
            {
              (*records_friends)[total_friends++] = buf_lnof.tab[k];
            }
          }
        }
        lnof_block = buf_lnof.nextBlock;
      }
    }

    if (stop_scanning)
      break;
  }

  // Print results
  printf("\n=== FRIENDS OF STUDENT %d ===\n", student_id);
  if (total_friends == 0)
  {
    printf("No friends found (no positive ratings)\n");
  }
  else
  {
    for (long i = 0; i < total_friends; i++)
    {
      qsort(*records_friends, total_friends, sizeof(t_rec), compare_records);
      printf("To: %d, Rating: %+d, Timestamp: %d\n", // ✅ Use %+d to show + sign
             (*records_friends)[i].ToStudentId,
             (*records_friends)[i].Rating,
             (*records_friends)[i].Timestamp);
    }
  }
  printf("Total friends found: %ld\n\n", total_friends);

  return total_friends;
}