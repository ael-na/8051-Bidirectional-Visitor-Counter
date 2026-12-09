#include <reg51.h>

sbit RS = P3^4;   
sbit EN = P3^5;   
sbit S1 = P3^2;   
sbit S2 = P3^3;   
sbit RELAY = P2^0; 
sbit STATUS_LED = P0^0; 

unsigned int total_in = 0;
unsigned int total_out = 0;
int current_inside = 0;

void delay(unsigned int time) {
    unsigned int i, j;
    for(i=0; i<time; i++)
        for(j=0; j<500; j++);
}

void lcd_cmd(unsigned char cmd) { 
	P1 = cmd; 
	RS = 0; 
	EN = 1; 
	delay(2); 
	EN = 0; 
}
void lcd_data(unsigned char dat) {
	P1 = dat;
	RS = 1;
	EN = 1;
	delay(2);
	EN = 0; }

void lcd_write_string(char *str) { 
while(*str) lcd_data(*str++); 
}

void lcd_init() {
    delay(100);
    lcd_cmd(0x38); 
    lcd_cmd(0x0C); 
    lcd_cmd(0x01); 
    delay(10); 
}

void display_stats() {
    lcd_cmd(0x80);
    lcd_write_string("IN:");
    lcd_data((total_in / 10) + 48); lcd_data((total_in % 10) + 48);
    lcd_write_string("  OUT:");
    lcd_data((total_out / 10) + 48); lcd_data((total_out % 10) + 48);
    lcd_cmd(0xC0);
    lcd_write_string("OCCUPANTS: ");
    lcd_data((current_inside / 10) + 48); lcd_data((current_inside % 10) + 48);
}

void main() {
    unsigned char state = 0; 
    lcd_init();
	
    lcd_write_string(" Bidirectional ");
    lcd_cmd(0xC0);
    lcd_write_string(" Counter Start ");
    delay(1000);
    lcd_cmd(0x01);

    RELAY = 1; 

    while(1) {
        display_stats();
        if (state == 0) { 
            if (S1 == 0) state = 1;      
            else if (S2 == 0) state = 2; 
        }
        
        else if (state == 1) { 
            if (S2 == 0) {
                total_in++;
                current_inside++;
                state = 3; 
            }
            if(S1 == 1 && S2 == 1) state = 0; 
        }
        
        else if (state == 2) { 
            if (S1 == 0) {
                if(current_inside > 0) {
                    total_out++;
                    current_inside--;
                }
                state = 3; 
            }
            if(S1 == 1 && S2 == 1) state = 0;
        }
        
        else if (state == 3) { 
            if (S1 == 1 && S2 == 1) {
                delay(200); 
                state = 0;
            }
        }

        if(current_inside > 0){
					RELAY = 0;
          STATUS_LED = 0;}					
        else {
            current_inside = 0;
            RELAY = 1;
            STATUS_LED = 0;					
        }
        
        delay(1);
    }
}
