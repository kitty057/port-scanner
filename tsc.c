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
    // compiled with `gcc -static -Wall -Wextra -O3 tsc.c -o tsc`
    char *ip = "";
    i32 port = 0;
    i32 ports[3] = {1, 2};
    i32 sock = 1;
    bool portarg = false;
    bool portrangearg = false;
    for (i32 i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "--h") == 0 || strcmp(argv[i], "help") == 0 || strcmp(argv[i], "h") == 0) {
            printf("%s --ip/ip: sets the IP you want to scan.\n%s --port/-p/port/p: sets the port you want to scan.\n%s --port-range/-pr/portrange/pr: sets the range if ports you want to scan. id est: `%s --ip 192.168.0.1 --port-range 1 65536` scans all ports to see if they're open on 192.168.0.1 through ports 1 and 65,536 locally.\n", argv[0], argv[0], argv[0], argv[0]);
        }
        if (strcmp(argv[i], "--ip") == 0 && i + 1 < argc || strcmp(argv[i], "ip") == 0 && i + 1 < argc) {
            ip = argv[i+1];
        }
        if (strcmp(argv[i], "--port") == 0 && i + 1 < argc || strcmp(argv[i], "port") == 0 && i + 1 < argc || strcmp(argv[i], "p") == 0 && i + 1 < argc || strcmp(argv[i], "-p") == 0 && i + 1 < argc) {
            if (portrangearg) {
                printf("don't use --port-range with --port.\n");
                exit(255);
            }
            port = strtol(argv[i+1], NULL, 0);
            portarg = true;
        }
        if (strcmp(argv[i], "--port-range") == 0 && i + 2 < argc || strcmp(argv[i], "portrange") == 0 && i + 2 < argc || strcmp(argv[i], "-pr") == 0 && i + 2 < argc || strcmp(argv[i], "pr") == 0 && i + 2 < argc) {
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
