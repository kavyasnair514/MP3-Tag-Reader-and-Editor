#include <stdio.h>
#include "edit.h"
#include<string.h>
#include "types.h"


Status read_and_validate_edit_args(char *argv[],EditInfo *edtInfo,int argc){
     if(argc<5){
        return e_failure;
     }
     char *ret=strchr(argv[4],'.');
        if(ret!=NULL && ret!=argv[4] && strcmp(ret,".mp3")==0){
            edtInfo -> src_mp3_fname = argv[4];
        }
                
        else{
                 printf("Invalid  source file name\n");
                 return e_failure;
        }
        char *arr[6]={"-t","-A","-a","-y","-c","-C"};
        int flag=0;
        for(int i=0;i<6;i++){
            if(strcmp(argv[2],arr[i])==0){
               flag=1;
               break;
            }
        }
        if(!flag){
            printf("Invalid  tag symbol\n");
            return e_failure;
        }
        edtInfo->tmp_mp3_fname="temp.mp3";
        return e_success;

}
Status open_files(EditInfo *edtInfo){
    edtInfo->fptr_src_mp3 = fopen(edtInfo->src_mp3_fname,"rb");
    if(edtInfo->fptr_src_mp3 == NULL){
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n",edtInfo->src_mp3_fname );
        return e_failure;
    }

    edtInfo->fptr_tmp_mp3 = fopen(edtInfo->tmp_mp3_fname,"wb");
    if(edtInfo->fptr_tmp_mp3 == NULL){
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n",edtInfo->tmp_mp3_fname );
        return e_failure;
    }

    return e_success;

}

Status edit_data(EditInfo *edtInfo,char *argv[]){
    uint size =0;
    if(fread(&size,1,4,edtInfo->fptr_src_mp3)!=4){
        return e_failure;
    }
    char *ptr=(char*)&size;
    for(int i=0;i<2;i++){
        char temp=ptr[i];
        ptr[i]=ptr[3-i];
        ptr[3-i]=temp;
    }
    edtInfo->size_tag_data=size;
    
    uint new_sz=strlen(argv[3])+1;
    ptr=(char*)&new_sz;
    for(int i=0;i<2;i++){
        char temp=ptr[i];
        ptr[i]=ptr[3-i];
        ptr[3-i]=temp;
    }
    if(fwrite(&new_sz,1,4,edtInfo->fptr_tmp_mp3)!=4){
        return e_failure;
    }
    
    char buffer[3];
    if(fread(buffer,1,3,edtInfo->fptr_src_mp3)!=3){
        printf("Unable to read the flag\n");
        return e_failure;
    }
    if(fwrite(buffer,1,3,edtInfo->fptr_tmp_mp3)!=3){
        printf("Unable to copy the flag\n");
        return e_failure;
    }
    if(fwrite(argv[3],1,strlen(argv[3]),edtInfo->fptr_tmp_mp3)!=strlen(argv[3])){
        return e_failure;
    }
    fseek(edtInfo->fptr_src_mp3,edtInfo->size_tag_data-1,SEEK_CUR);

    char buffers;
    size_t bytes_read;
    while((bytes_read=fread(&buffers,1,sizeof(buffers),edtInfo->fptr_src_mp3))>0)
    {
        if(fwrite(&buffers,1,bytes_read,edtInfo->fptr_tmp_mp3)!=bytes_read)
        {
            return e_failure;
        }
    }
    fclose(edtInfo->fptr_src_mp3);
    fclose(edtInfo->fptr_tmp_mp3);
    if (remove("sample.mp3") != 0){
        printf("Failed to remove sample.mp3\n");
        return e_failure;
    }
    if (rename("temp.mp3", "sample.mp3") != 0){
        printf("Failed to rename temp.mp3\n");
        return e_failure;
    }
    return e_success;
}
Status copy_data(EditInfo *edtInfo){
    uint size =0;
    if(fread(&size,1,4,edtInfo->fptr_src_mp3)!=4){
        return e_failure;
    }
    if(fwrite(&size,1,4,edtInfo->fptr_tmp_mp3)!=4){
        return e_failure;
    }
    char *ptr=(char*)&size;
    for(int i=0;i<2;i++){
        char temp=ptr[i];
        ptr[i]=ptr[3-i];
        ptr[3-i]=temp;
    }
    if(size<0){
        return e_failure;
    }
    
    char buffer[3];
    if(fread(buffer,1,3,edtInfo->fptr_src_mp3)!=3){
        printf("Unable to read the flag\n");
        return e_failure;
    }
    if(fwrite(buffer,1,3,edtInfo->fptr_tmp_mp3)!=3){
        printf("Unable to copy the flag\n");
        return e_failure;
    }
    char buffers[size];
    if(fread(buffers,1,size-1,edtInfo->fptr_src_mp3)!=size-1){
        return e_failure;
    }
    if(fwrite(buffers,1,size-1,edtInfo->fptr_tmp_mp3)!=size-1){
        return e_failure;
    }
    return e_success;
}
Status do_editing(EditInfo *edtInfo,char *argv[]){
    if(open_files(edtInfo)==e_failure){
        printf("Failed to open required files.\n");
        return e_failure;
        }
    char buffer[10];
    if(fread(buffer,1,10,edtInfo->fptr_src_mp3)!=10){
        printf("Unable to read the header data\n");
        return e_failure;
    }
    if(fwrite(buffer,1,10,edtInfo->fptr_tmp_mp3)!=10){
        printf("Unable to copy the header data\n");
        return e_failure;
    }
    char buffers[5];


       if(fread(buffers,1,4,edtInfo->fptr_src_mp3)!=4){
            printf("Unable to read the tag ID\n");
            return e_failure;
        }
        if(fwrite(buffers,1,4,edtInfo->fptr_tmp_mp3)!=4){
            printf("Unable to copy the tag ID\n");
            return e_failure;
        }
        buffers[4]='\0';
        char *arr[6]={"-t","-A","-a","-y","-c","-C"};
        char *tag[6]={"TIT2","TPE1","TALB","TYER","TCON","COMM"};
        
        int index = -1;
         for(int i=0;i<6;i++)
         {
            if(strcmp(argv[2],arr[i])==0)
            {
                index = i;
                break;
            }
        
        }

        for(int i=0;i<6;i++)
         {
            if(strcmp(tag[index],buffers)==0)
            {
                edit_data(edtInfo,argv);
                break;
            }
            else
            {
                copy_data(edtInfo);
            }

        }
   
    return e_success;

}
