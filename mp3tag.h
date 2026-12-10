#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define IDs_len 7 
#define options_len 6

extern char *IDs[];
extern char *IDs2[];
extern char *options[];
extern char v1sizes[];

#ifndef MP3TAG_H
#define MP3TAG_H

typedef unsigned int uint;

typedef enum{
    success,
    failure
} Status;

typedef enum{
    none,
    help,
    view,
    edit,
    extract,
    rep_img,
    delete
} ModeType;

typedef struct
{
    //uint extended_header_size;
    char *fname;
    char *header_buffer;
    uint header_size;
    char version[4];

    uint IDs_content_size[IDs_len];
    char *IDs_content[IDs_len];
    char *COMMcont;

    char *v1genre;
}TagInfo;

ModeType check_mode(int, char *argv[]);

void help_view();

Status validate_input(int, char *argv[]);

Status assign_tag_info(TagInfo *, int, char *argv[]);

Status find_assign_version(TagInfo *, char *); 

uint calculate_syncsafe_int(char *);

uint calculate_3byte_int(char *);

uint calculate_int(char *);

void initialize_ID_content_arr(TagInfo *);

void view_tag(TagInfo *);

void edit_tag(TagInfo *, char *argv[]);

void extract_image(TagInfo *);
   
void replace_image(TagInfo *, char *argv[]);

void delete_id(TagInfo *, char *argv[]);

void convert_utf16(char *ptr, int size);

#endif