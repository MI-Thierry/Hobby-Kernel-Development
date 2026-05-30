void print(const char* msg);
void printnl();
void println(const char* msg);
void print_int(int num);
char read_char();
void read_line(char* buffer);
void memset(void* buffer, int val, int size);
int strlen(const char* str);
int strcmp(const char* lstr, const char* rstr);
int disk_write(void* buffer, int start, int size);
int disk_read(void* buffer, int start, int count);

void shutdown();

void main()
{
    println("Welcome to Our kernel!");
    int exit = 1;
    char cmd[100];
    while(exit){
        print("Kernel>> ");
        read_line(cmd);
        if (strcmp(cmd, "exit") == 0){
            print("Bye!");
            break;
        } else if (strcmp(cmd, "read") == 0){
            char buffer[512];
            memset(buffer, 0, sizeof(buffer));
            disk_read(buffer, 5, 1);
            println(buffer);
        } else if (strcmp(cmd, "write") == 0){
            const char* msg = "This is kernel development";
            int result = disk_write(msg, 6, 26);
            if (result == 0){
                println("The data is written successfully.");
                char buffer[512];
                memset(buffer, 0, sizeof(buffer));
                disk_read(buffer, 6, 1);
                println(buffer);
            }
        }
    }
    shutdown();
}


void memset(void* buffer, int val, int size){
    char* buf = (char*)buffer;
    for(int i = 0; i < size; i++){
        buf[i] = (unsigned char)val;
    }
}

int strcmp(const char* lstr, const char* rstr){
    if (lstr == rstr){
        return 0;
    }
    if (strlen(lstr) > strlen(rstr)){
        return -1;
    }
    if (strlen(lstr) < strlen(rstr)){
        return 1;
    }
    int i = 0;
    while(lstr[i] != 0){
        if (lstr[i] > rstr[i]){
            return -1;
        }

        if (lstr[i] < rstr[i]){
            return 1;
        }
        i++;
    }
    return 0;
}

int strlen(const char* str){
    int i = 0;
    while(str[i] != 0){
        i++;
    }
    return i;
}

void shutdown() {
    __asm__ __volatile__(
        "mov $0x5307, %%ax\n"
        "mov $0x0001, %%bx\n"
        "mov $0x0003, %%cx\n"
        "int $0x15\n"
        :
        :
    );
}

char read_char(){
    unsigned int ax;

    __asm__ __volatile__(
        "mov $0x0, %%ah\n"
        "int $0x16\n"
        "mov %%ax, %0\n"
        : "=r"(ax)
        :
        : "ax"
    );
    return (char)(ax & 0x00ff);
}

void read_line(char* buffer){
    int i = 0;
    while(1){
        char c = read_char();
        if (c == '\r'){
            buffer[i] = '\0';
            print("\r\n");
            break;
        }
        buffer[i++] = c;
        char echo[2] = { c, '\0' };
        print(echo); 
    }
}

void print(const char* msg) {
    int i = 0;
    while(msg[i] != 0) {
        __asm__ __volatile__(
            "xor %%bx, %%bx\n"
            "int $0x10\n"
            : /* No output */
            : "a"(0x0e00 | (unsigned int)msg[i])
            : "bx"
        );
        i++;
    }
}

void println(const char* msg){
    print(msg);
    print("\r\n");
}

void printnl() {
    print("\r\n");
}

void print_int(int num){
    char buffer[11];
    memset(buffer, 0, sizeof(buffer));

    if (num == 0){
        print("0");
    }

    if (num < 0){
        print("-");
        num = -num;
    }
    int i = 0;
    while (num > 0){
        int digit = num % 10;
        buffer[i++] = (char)(digit + 0x30);
        num /= 10;
    }
    
    for(int j = i - 1; j >= 0; j--){
        char echo[2] = {buffer[j], '\0'};
        print(echo);
    }
}

int disk_read(void* buffer, int start, int count) {
    int ax = 0;
    __asm__ __volatile__(
        "int $0x13\n"
        : "=a"(ax)
        : "a"(0x0200 | count), "c"(0x0000 | start), "d"(0x0000), "b"(buffer)
        //: "ax"
    );

    if (!ax & 0xff00){
        print("Disk read error: ");
        print_int(ax & 0xff00);
        printnl();
        return -1;
    }

    if ((ax & 0x00ff) != count) {
        println("Failed to read all sectors.");
        return -1;
    }
    return 0;
}

int disk_write(void* buffer, int start, int size){
    int sectors = (size / 512) + 1;
    int ax = 0;
    __asm__ __volatile__(
        "int $0x13"
        : "=a"(ax)
        : "a"(0x0300 | sectors), "c"(0x0000 | start), "d"(0x0000), "b"(buffer)
    );

    if (!ax & 0xff00){
        print("Disk write error: ");
        print_int(ax & 0xff00);
        printnl();
        return -1;
    }

    if ((ax & 0x00ff) != sectors) {
        println("Failed to write all sectors.");
        return -1;
    }
    return 0;
}