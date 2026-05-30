all: image_file.img

bootloader.bin: entry.asm
	nasm -f bin entry.asm -o bootloader.bin

kernel.o: kernel.c
	ia16-elf-gcc -ffreestanding -c kernel.c -o kernel.o

kernel.bin: kernel.o
	ia16-elf-ld -Ttext 0x0 --oformat binary kernel.o -o kernel.bin

image_file.img: bootloader.bin kernel.bin file.dat
	dd if=/dev/zero of=image_file.img bs=1024 count=1440
	dd if=bootloader.bin of=image_file.img conv=notrunc
	dd if=kernel.bin of=image_file.img seek=1 conv=notrunc
	dd if=file.dat of=image_file.img seek=4 conv=notrunc

run: image_file.img
	qemu-system-x86_64 -fda image_file.img

clean:
	rm -f *.bin *.o *.img