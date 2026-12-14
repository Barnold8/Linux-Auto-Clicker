#include <stdio.h>
#include <stdlib.h>
#include <libevdev/libevdev.h>
#include <libevdev/libevdev-uinput.h>
#include <unistd.h>
#include <ctype.h>
#include <signal.h>
// using https://www.youtube.com/watch?v=0uzQdJAAGt0 as my learning media
// Note: comments are just self documentation so I know what everything does as im learning it


int eventLoop = 1;	


int help(char* arg){
	
	int counter = 0;

	while(arg[counter] != '\0'){
	    counter++;		
	}
	if(counter == 2){
		if(arg[0] == '-' && arg[1] == 'h'){
			
			fprintf(stderr, "Usage: %s <interval> [use_seconds]\n\n", "autoClicker");
			fprintf(stderr, "Arguments:\n");
			fprintf(stderr, "  <interval>     Delay between clicks in microseconds (default)\n");
			fprintf(stderr, "  [use_seconds]  Optional (1 or 0): treat <interval> as seconds instead\n");

			return 1;
		}
	}

	return 0;
}

int ynPrompt(char* prompt){

	
	printf(prompt);

	int c = getchar();

	if (tolower(c) == 'y') {
		return 1;
	} else {
		return 0;
	}


}

struct virtualDevice{ // just a wrapper for holding the device and the error code associated with creating the device
	struct libevdev_uinput *uinput_dev; 
	int code; 
};

void handleInterrupt(int s){
	eventLoop = 0;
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


int defineTime(char* number, int toSeconds){
// need to convert char* to int	

	int num = atoi(number);
	if(num == 0){
		printf("WARNING: The time between clicks was set to 0 because the input given was either incorrect or malformed. You put %s\n",number);
		return num;
	}

	if(toSeconds >= 1){
		num = num * 1000000;
		return num;
	}

	return num;
}


int main(int argc, char* argv[]){

	signal(SIGINT,handleInterrupt);

	int num = 0;
	int writeEventCode = 0;
	int boundary = 1000000 / 2;

	struct libevdev *dev = createMouse();// This just just instantiates a new device, could be mouse, keyboard anything basically	
	struct virtualDevice vd = createDevice(dev);

	// we literally don't care what the user puts in the second arg. If it exists, thats fine enough for me
	if(argc == 2){
		if(help(argv[1])){
			exit(0);
		}
		num = defineTime(argv[1],0);
	}else if(argc >= 3){
		num = defineTime(argv[1],1);
	}else{
		num = 1000000 * 5;
	}
	
	if(vd.code != 0){
		perror("Error creating uinput device.");
		exit(-1);
	}
	if(num <= boundary){ // precautions and prompt the user

		int answer = ynPrompt("Are you sure you want the autoclicker to run at max capacity?\n\nThis has an extremely high probability of lagging or crashing the program the clicks are sent to.\n\n\nY\\N:");
		if(answer == 0){
			num = defineTime("5",1); 
		}

	}

	while(eventLoop){
		printf("s\n");
		usleep(num); // free the CPU!!!!
		writeEventCode = libevdev_uinput_write_event(vd.uinput_dev,EV_KEY,BTN_LEFT,1);
		if(writeEventCode < 0){
			printf("WARNING: could not write event \"Left mouse down\" to the kernel");
		}

		writeEventCode = libevdev_uinput_write_event(vd.uinput_dev,EV_SYN,SYN_REPORT,0);	
		if(writeEventCode < 0){
			printf("WARNING: could send event \"SYN\" to the kernel");
		}
		usleep(num); // free the CPU!!!!
		writeEventCode = libevdev_uinput_write_event(vd.uinput_dev,EV_KEY,BTN_LEFT,0);
		if(writeEventCode < 0){
			printf("WARNING: could not write event \"Left mouse up\" to the kernel");
		}
		writeEventCode = libevdev_uinput_write_event(vd.uinput_dev,EV_SYN,SYN_REPORT,0);			
		if(writeEventCode < 0){
			printf("WARNING: could send event \"SYN\" to the kernel");
		}
	}

	libevdev_uinput_destroy(vd.uinput_dev); // cleanup

	return 0;
}
