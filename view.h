#ifndef VIEW_H
#define VIEW_H
#include <stdio.h>

#include "types.h" 

typedef struct _ViewInfo
{
    char *src_mp3_fname;
    FILE *fptr_src_mp3;
    long size_tag_data;

} ViewInfo;

Status read_and_validate_view_args(char *argv[], ViewInfo *vieInfo);
Status do_viewing(ViewInfo *vieInfo);
Status open_file(ViewInfo *vieInfo);
void print_tagfield(ViewInfo *vieInfo);
Status read_and_convert_size(ViewInfo *vieInfo);
void print_tagdata(ViewInfo *vieInfo);

#endif