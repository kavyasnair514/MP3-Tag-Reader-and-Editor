#ifndef EDIT_H
#define EDIT_H
#include <stdio.h>

#include "types.h" 
typedef struct _EditInfo
{
    char *src_mp3_fname;
    FILE *fptr_src_mp3;
    char *tmp_mp3_fname;
    FILE *fptr_tmp_mp3;
    long size_tag_data;

} EditInfo;

Status read_and_validate_edit_args(char *argv[], EditInfo *edtInfo,int argc);
Status do_editing(EditInfo *edtInfo,char *argv[]);
Status open_files(EditInfo *edtInfo);
Status edit_data(EditInfo *edtInfo,char *argv[]);
Status copy_data(EditInfo *edtInfo);
#endif