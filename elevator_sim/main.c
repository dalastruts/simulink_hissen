#include "ele_0110.h"
#include <stdio.h>
#include <unistd.h>

#include "simulation/elevator.h"

int main(int argc, char *argv[]) {

    elevator_h e;
    
    int light_control = 0x00;

    /* Before we start, we must initialise the simulation */
    int ret;
    if ((ret = start_elevator(&e))) {
        fprintf(stderr, "Failed to initialise elevator simulator: %d\n", ret);
        return 1;
    }

    ele_0110_initialize();
    ele_0110_terminate();
    
    while(1)
    {
        ele_0110_step();

        /* Inputs*/
        // check which button is pressed
        switch (get_button_state(e)){
            case BUTTON_STATE_FLOOR0:
                ele_0110_U.Floor0_Button = 1;
                break;

            case BUTTON_STATE_FLOOR1:
                ele_0110_U.Floor1_Button = 1;
                break;
            
            case BUTTON_STATE_FLOOR2:
                ele_0110_U.Floor2_Button = 1;
                break;

            case BUTTON_STATE_FLOOR3:
                ele_0110_U.Floor3_Button = 1;
                break;

            case BUTTON_STATE_FLOOR4:
                ele_0110_U.Floor4_Button = 1;
                break;

            case BUTTON_STATE_EMERGENCY:
                ele_0110_U.E_Button = 1;
                break;
            
            default:
                ele_0110_U.Floor0_Button = 0;
                ele_0110_U.Floor1_Button = 0;
                ele_0110_U.Floor2_Button = 0;
                ele_0110_U.Floor3_Button = 0;
                ele_0110_U.Floor4_Button = 0;
                ele_0110_U.E_Button = 0;
        }
        //position
        ele_0110_U.position = get_cart_position(e);

        /*Outputs*/
        set_motor_speed(e, ele_0110_Y.o_speed);
        
        usleep(100000);///////////////////

        

        if (ele_0110_Y.door_state ==1){  // if reach some floor, door is opened
            
            //set_motor_speed(e, 0);
            //usleep(50000);
            //usleep(30000);
            set_doors_open(e, true);
            
            
            printf("Door is open!\n");           
        }
        else {
            set_doors_open(e, false);
            //printf("Door is closed!\n");
        }

        int light_control = 0x00;
        if (ele_0110_Y.emergency_light) light_control = light_control | LAMP_STATE_EMERGENCY;
        if (ele_0110_Y.Floor0_light)    light_control = light_control | LAMP_STATE_FLOOR0;
        if (ele_0110_Y.Floor1_light)    light_control = light_control | LAMP_STATE_FLOOR1;
        if (ele_0110_Y.Floor2_light)    light_control = light_control | LAMP_STATE_FLOOR2;
        if (ele_0110_Y.Floor3_light)    light_control = light_control | LAMP_STATE_FLOOR3;
        if (ele_0110_Y.Floor4_light)    light_control = light_control | LAMP_STATE_FLOOR4;

        set_lamp_state(e, light_control);
        /*if (ele_0110_Y.emergency_light == 1){
            set_lamp_state(e, LAMP_STATE_EMERGENCY);

            printf("Emergency light on. speed = %f\n", ele_0110_Y.o_speed);
            }

            else if (ele_0110_Y.Floor0_light == 1){ // button press happens, floor light be set on
                set_lamp_state(e, LAMP_STATE_FLOOR0);
                printf("Floor0 light on. speed = %f\n", ele_0110_Y.o_speed);
            }

            else if (ele_0110_Y.Floor1_light == 1){
                set_lamp_state(e, LAMP_STATE_FLOOR1);

                printf("Floor1 light on. speed = %f\n", ele_0110_Y.o_speed);
            }

            else if (ele_0110_Y.Floor2_light == 1){
                set_lamp_state(e, LAMP_STATE_FLOOR2);

                printf("Floor2 light on. speed = %f\n", ele_0110_Y.o_speed);
            }

            else if (ele_0110_Y.Floor3_light == 1){
                set_lamp_state(e, LAMP_STATE_FLOOR3);

                printf("Floor3 light on. speed = %f\n", ele_0110_Y.o_speed);
            }

            else if (ele_0110_Y.Floor4_light == 1){
                set_lamp_state(e, LAMP_STATE_FLOOR4);

                //set_motor_speed(e, ele_0110_Y.o_speed);
                printf("Floor4 light on. speed = %f\n", ele_0110_Y.o_speed);
            }

            

            else{
                set_lamp_state(e, 0);
                //set_motor_speed(e, ele_0110_Y.o_speed);
                //printf("Stop state. Door is closed.\n");
            }*/
        
            set_motor_speed(e, ele_0110_Y.o_speed);
        
     //usleep(100000);
    }
}
