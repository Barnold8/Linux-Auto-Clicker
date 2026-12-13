#include <stdio.h>
#include <stdlib.h>
#include <libevdev/libevdev.h>
#include <libevdev/libevdev-uinput.h>
#include <unistd.h>
//#include 


// using https://www.youtube.com/watch?v=0uzQdJAAGt0 as my learning media
// Note: comments are just self documentation so I know what everything does as im learning it
int main(int argc, char* argv[]){

	int eventLoop = 1;

	struct libevdev *dev = libevdev_new(); // This just just instantiates a new device, could be mouse, keyboard anything basically


	// maybe make this a function for readability and cleanliness. Note: these definitions and documentation can be found in libevdev.h
	libevdev_set_name(dev,"AutoClicker"); 	// sets name for other programs if needed, there are other functions to set stuff like ID and product ID
        
	libevdev_enable_event_type(dev,EV_REL); // allow device relative movement	
	libevdev_enable_event_code(dev,EV_REL, REL_X,NULL);
	libevdev_enable_event_code(dev,EV_REL, REL_Y,NULL);


	libevdev_enable_event_type(dev,EV_KEY); // allow device button clicks	
	libevdev_enable_event_code(dev,EV_KEY, BTN_LEFT,  NULL);    	
	libevdev_enable_event_code(dev,EV_KEY, BTN_RIGHT, NULL); 
	libevdev_enable_event_code(dev,EV_KEY, BTN_MIDDLE,NULL);






	struct libevdev_uinput *uinput_dev = NULL;
	
	// pass dev since its our device pointer, LIBEVDEV_UINPUT_OPEN_MANAGED just says "libevdev, you manage it for me pls", and passing uinput_dev so the function can initialise the struct for me 
	int code = libevdev_uinput_create_from_device(dev,LIBEVDEV_UINPUT_OPEN_MANAGED,&uinput_dev);

	if(code != 0){
		perror("Error creating uinput device.");
		exit(-1);
	}


	while(eventLoop){

		usleep(10000); // free the CPU!!!!
		
	}

	return 0;
}
