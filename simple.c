#include <stdio.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <unistd.h>
#include <pthread.h>



typedef void *(*thread_fn)(void *);


int main (int argc, char *argv[]){

        int fd;
        struct stat st;
        unsigned char *code;
        int len;

        if (argc < 2){
                printf("Usage: simple <shellcode.bin>\n");
                return -1;
        }

        if (stat(argv[1], &st) < 0){
                printf("Error in stat\n");
                return -1;
        }

        if ((fd = open(argv[1], O_RDONLY)) < 0){
                printf("Couldn't open a file\n");
                return -1;
        }

        //st.st_size
        if ((code = mmap(NULL, st.st_size, PROT_READ|PROT_WRITE,MAP_ANON|MAP_PRIVATE,0,0)) == NULL){
                printf("Error mapping\n");
                return -1;
        }
        if ((len = read(fd, code, st.st_size)) == -1){
                printf("Error reading\n");
                return -1;
        }

        if(mprotect(code, len, PROT_READ|PROT_EXEC) == -1){// PROT_READ not really needed tbh
                printf("Error setting protection\n");
                return -1;
        }



        printf("st_size: %d\n",st.st_size);
        printf("len: %d\n",len);

        //casting to a pointer to a function and calling it
        //((void(*)()) code)();

        //thread example:
        pthread_t thread;
        int rc = pthread_create(&thread, NULL, (thread_fn)code, NULL);
        if (rc == 0)
                pthread_join(thread,NULL); //wait here if thread is still running

}
