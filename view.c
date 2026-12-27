#include <stdio.h>
#include "view.h"
#include<string.h>
#include "types.h"

Status read_and_validate_view_args(char *argv[],ViewInfo *vieInfo){
     char *ret=strchr(argv[2],'.');
        if(ret!=NULL && ret!=argv[2] && strcmp(ret,".mp3")==0){
            vieInfo -> src_mp3_fname = argv[2];
        }
                
        else{
                 printf("Invalid  source file name\n");
                 return e_failure;
        }
        return e_success;

}

Status open_file(ViewInfo *vieInfo){
    vieInfo->fptr_src_mp3 = fopen(vieInfo->src_mp3_fname,"rb");
    if(vieInfo->fptr_src_mp3 == NULL){
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n",vieInfo->src_mp3_fname );
        return e_failure;
    }
    return e_success;
}
void print_tagfield(ViewInfo *vieInfo)
{
    char *tag[6]={"TPE1","TIT2","TALB","TYER","TCON","COMM"};
    char *arr[6]={"Artist","Tittle","Album","Year","Genre","Comment"};
    char buffer[5];
    if(fread(buffer,1,4,vieInfo->fptr_src_mp3)!=4){
        printf("Unable to read tag ID\n");
        return;
    }
    buffer[4]='\0';
   
    for(int i=0;i<6;i++){
        if(strcmp(buffer,tag[i])==0){
            printf("%s : ",arr[i]);
            return ;
        }
    }
    
}
Status read_and_convert_size(ViewInfo *vieInfo){
    uint size =0;
    if(fread(&size,1,4,vieInfo->fptr_src_mp3)!=4){
        return e_failure;
    }
    char *ptr=(char*)&size;
    
    for(int i=0;i<2;i++){
        char temp=ptr[i];
        ptr[i]=ptr[3-i];
        ptr[3-i]=temp;
    }
    vieInfo->size_tag_data=size;
    //printf("%d\n",size);
    return e_success;

}
void print_tagdata(ViewInfo *vieInfo){
    uint size=vieInfo->size_tag_data;
    if(size==0){
        return;
    }
    char buffer[size];
    if(fread(buffer,1,size-1,vieInfo->fptr_src_mp3)!=size-1){
        printf("Unable to read tag data\n");
        return;
    }
    buffer[size-1]='\0';
    
    
    printf("%s\n",buffer);
}

Status do_viewing(ViewInfo *vieInfo){
    if(open_file(vieInfo)==e_failure){
        printf("Failed to open required file.\n");
        return e_failure;
        }
    fseek(vieInfo->fptr_src_mp3,10,SEEK_SET);
    printf("---------------------MP3 Tag Details------------------------\n");
    for(int i=0;i<6;i++){
        print_tagfield(vieInfo);
        if(read_and_convert_size(vieInfo)==e_failure){
            printf("Failed to and convert tag data size.\n");
        }
        fseek(vieInfo->fptr_src_mp3,3,SEEK_CUR);
        print_tagdata(vieInfo);
    }
    printf("--------------------------------------------------------------\n");
    return e_success;

}
