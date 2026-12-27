#include <stdio.h>
#include "view.h"
#include "edit.h"
#include<string.h>
#include "types.h"

OperationType check_operation_type(char *);

int main(int argc,char *argv[]){
    if(check_operation_type(argv[1])==e_view){
        ViewInfo vieInfo;
        if(read_and_validate_view_args(argv,&vieInfo)==e_success){
                if( do_viewing(&vieInfo)==e_success){
                        printf("viewing completed successfully\n");
                }
                else{
                      printf("viewing failed\n");
                      return 0;   
                }
        }
        else{
                printf("Argument validation failed\n");
                return 0; 
        
        }
}
if(check_operation_type(argv[1])==e_edit){
        EditInfo edtInfo;
        if(read_and_validate_edit_args(argv,&edtInfo,argc)==e_success){
                if( do_editing(&edtInfo,argv)==e_success)
                {
                        printf("Editing completed successfully\n");
                }
                else{
                      printf("Editing failed\n");
                      return 0;   
                }
        }
        else{
                printf("Argument validation failed\n");
                return 0; 
        
        }
}
 if(check_operation_type(argv[1])==e_unsupported){
         printf("Unsupported operation. Use -v for viewing or -e for editing.\n");
         return 0;

        }

}

OperationType check_operation_type(char *symbol){
    if(strcmp(symbol,"-v")==0){
        return e_view;
    }
    else if(strcmp(symbol,"-e")==0){
        return e_edit;
    }
    else{
        return e_unsupported;
    }
}