#include <stdio.h>
#include <stdlib.h>
#include <libevdev/libevdev.h>
#include <libevdev/libevdev-uinput.h>
#include <unistd.h>

// using https://www.youtube.com/watch?v=0uzQdJAAGt0 as my learning media
// Note: comments are just self documentation so I know what everything does as im learning it

struct virtualDevice{ // just a wrapper for holding the device and the error code associated with creating the device
	struct libevdev_uinput *uinput_dev; 
	int code; 
};

void handleInterrupt(int signal, int* runningBool){

	*runningBool = 0;	
}

struct libevdev* createMouse(){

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

	libevdev_enable_event_type(dev,EV_SYN); // Says to the kernel, "actually do something with this than only writing it" 
	libevdev_enable_event_code(dev,EV_SYN,SYN_REPORT,NULL); 

	return dev;
}

struct virtualDevice createDevice(struct libevdev *dev) {
	struct libevdev_uinput *uinput_dev = NULL;
	
	// pass dev since its our device pointer, LIBEVDEV_UINPUT_OPEN_MANAGED just says "libevdev, you manage it for me pls", and passing uinput_dev so the function can initialise the struct for me 
	int code = libevdev_uinput_create_from_device(dev,LIBEVDEV_UINPUT_OPEN_MANAGED,&uinput_dev); // essentially create the device from our blueprint "dev"

	struct virtualDevice vd = {uinput_dev,code};
	return vd;

} 


int main(int argc, char* argv[]){

	int eventLoop = 1;

	struct libevdev *dev = createMouse();// This just just instantiates a new device, could be mouse, keyboard anything basically	
	struct virtualDevice vd = createDevice(dev);

	if(vd.code != 0){
		perror("Error creating uinput device.");
		exit(-1);
	}


	while(eventLoop){

		usleep(100000); // free the CPU!!!!
		libevdev_uinput_write_event(vd.uinput_dev,EV_KEY,BTN_LEFT,1);
		libevdev_uinput_write_event(vd.uinput_dev,EV_SYN,SYN_REPORT,0);	
		
		usleep(100000); // free the CPU!!!!
		libevdev_uinput_write_event(vd.uinput_dev,EV_KEY,BTN_LEFT,0);	
		libevdev_uinput_write_event(vd.uinput_dev,EV_SYN,SYN_REPORT,0);	
	

	}

	libevdev_uinput_destroy(vd.uinput_dev); // cleanup


	return 0;
}
