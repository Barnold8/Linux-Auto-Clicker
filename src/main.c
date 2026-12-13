#include <stdio.h>
#include <stdlib.h>
#include <libevdev/libevdev.h>
#include <libevdev/libevdev-uinput.h>
#include <unistd.h>
// using https://www.youtube.com/watch?v=0uzQdJAAGt0 as my learning media
// Note: comments are just self documentation so I know what everything does as im learning it
	

int main(int argc, char* argv[]){

	int eventLoop = 1;

	struct libevdev *dev = libevdev_new(); // This just just instantiates a new device, could be mouse, keyboard anything basically
	struct libevdev_uinput *uinput_dev = NULL;
	
	// pass dev since its our device pointer, LIBEVDEV_UINPUT_OPEN_MANAGED just says "libevdev, you manage it for me pls", and passing uinput_dev so the function can initialise the struct for me 
	int code = libevdev_uinput_create_from_device(dev,LIBEVDEV_UINPUT_OPEN_MANAGED,&uinput_dev);

	if(code != 0){
		perror("Error creating uinput device. Error code %d",code);
		exit(-1);
	}


	while(1){

		usleep(10000); // free the CPU!!!!
		
	}

	return 0;
}
