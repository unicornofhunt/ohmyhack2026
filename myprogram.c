#include <unistd.h>
#include <string.h>
#include <sys/syscall.h>


int main(){

        const char* buf = "Hello world\n";
        const char* buf2 = "Hello from syscall\n";

        //1 - refers to file descriptor for stdout
        write(1,buf, strlen(buf));

        syscall(__NR_write,1,buf2, strlen(buf2));

        return 0;

}
