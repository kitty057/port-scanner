#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef int64_t i64;
typedef uint64_t u64;
typedef int32_t i32 ;
typedef uint32_t u32;
typedef uint16_t u16;
typedef int16_t i16;
typedef uint8_t u8;
typedef int8_t i8;
typedef float f32;
typedef double f64;

i32 main(int argc,char **argv){
    char *ip = "";
    i32 port = 0;
    i32 ports[16384] = {1, 2};
    i32 sock = 1;
    bool portarg = false;
    bool portrangearg = false;
    for (i32 i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--ip") == 0 && i + 1 < argc) {
            ip = argv[i+1];
        }
        if (strcmp(argv[i], "--port") == 0 && i + 1 < argc) {
            if (portrangearg) {
                printf("don't use --port-range with --port.\n");
                exit(255);
            }
            port = strtol(argv[i+1], NULL, 0);
            portarg = true;
        }
        if (strcmp(argv[i], "--port-range") == 0 && i + 2 < argc) {
            if (portarg) {
                printf("don't use --port-range with --port.\n");
                exit(255);
            }
            // low
            ports[0] = strtol(argv[i+1], NULL, 0);
            // high
            ports[1] = strtol(argv[i+2], NULL, 0);
        portrangearg = true;
        }
    }
    struct sockaddr_in addr={.sin_family=AF_INET,.sin_port=htons(port)};
    if (inet_pton(AF_INET,ip,&addr.sin_addr) != 1) {
        printf("bad ip\n");
        return 1;
    }
    struct timeval tval={.tv_sec=2,.tv_usec=0};
    if (portrangearg) {
        for (i32 i = ports[0]; i <= ports[1]; i++) {
            sock = socket(AF_INET,SOCK_STREAM,0);
            if (sock < 0) {
                printf("socket bad\n");
                return 1;
            }
            setsockopt(sock,SOL_SOCKET,SO_SNDTIMEO,&tval,sizeof tval);
            addr.sin_port = htons(i);
            i32 read = connect(sock,(struct sockaddr *)&addr,sizeof addr);
            if (read == 0) {
                printf("%d open %s\n", i, ip);
            }
            else if (read != 0) {
                printf("%d closed %s\n", i, ip);
            }
            close (sock);
        }
    }
    else if (portarg) {
        sock = socket(AF_INET,SOCK_STREAM,0);
        if (sock < 0) {
            printf("socket bad\n");
            return 1;
        }
        i32 reaD=connect(sock,(struct sockaddr *)&addr,sizeof addr);
        if(reaD==0){
            printf("%d open %s\n",port,ip);
        }
        else {
            printf("%d closed %s\n",port,ip);
        }
        close (sock);
    }
    close(sock);
}
