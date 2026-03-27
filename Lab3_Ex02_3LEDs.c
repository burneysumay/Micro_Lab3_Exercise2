#include <xc.h>

// --- CONFIGURATION BITS ---
// These must be at the very top to avoid syntax errors
#pragma config FOSC = XT        // Oscillator Selection bits (XT oscillator)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = OFF      // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOREN = ON       // Brown-out Reset Enable bit (BOR enabled)
#pragma config LVP = OFF        // Low-Voltage (Single-Supply) In-Circuit Serial Programming Enable bit
#pragma config CPD = OFF        // Data EEPROM Memory Code Protection bit
#pragma config WRT = OFF        // Flash Program Memory Write Enable bits
#pragma config CP = OFF         // Flash Program Memory Code Protection bit

#define _XTAL_FREQ 4000000      // 4 MHz Crystal Frequency

// --- GLOBAL VARIABLES ---
unsigned int count0 = 0;        // Software counter for Timer0 (1s task)
unsigned int count1 = 0;        // Software counter for Timer1 (2s task)

// --- INTERRUPT SERVICE ROUTINE ---
void __interrupt() My_ISR(void) {
    
    // Check if Timer0 caused the interrupt (8-bit Timer)
    if (INTCONbits.TMR0IF) {
        TMR0 = 61;              // Preload for 50ms interval
        count0++;
        if (count0 >= 20) {     // 50ms * 20 = 1000ms (1 Second)
            PORTBbits.RB0 = ~PORTBbits.RB0; // Toggle LED 1
            count0 = 0;
        }
        INTCONbits.TMR0IF = 0;  // Clear Flag
    }

    // Check if Timer1 caused the interrupt (16-bit Timer)
    if (PIR1bits.TMR1IF) {
        TMR1H = 0x0B;           // Preload High Byte (3036 dec)
        TMR1L = 0xDB;           // Preload Low Byte
        count1++;
        if (count1 >= 4) {      // 0.5s * 4 = 2000ms (2 Seconds)
            PORTBbits.RB2 = ~PORTBbits.RB2; // Toggle LED 3
            count1 = 0;
        }
        PIR1bits.TMR1IF = 0;    // Clear Flag
    }
}

// --- MAIN PROGRAM ---
void main(void) {
    // Port Configuration
    TRISBbits.TRISB0 = 0;       // RB0 as Output (LED 1)
    TRISBbits.TRISB2 = 0;       // RB2 as Output (LED 3)
    TRISDbits.TRISD0 = 0;       // RD0 as Output (LED 2)
    PORTB = 0x00;
    PORTD = 0x00;

    // Timer0 Initialization (8-bit)
    OPTION_REGbits.T0CS = 0;    // Internal Clock
    OPTION_REGbits.PSA = 0;     // Prescaler assigned to Timer0
    OPTION_REGbits.PS = 0b111;  // 1:256 Prescaler
    TMR0 = 61;

    // Timer1 Initialization (16-bit)
    T1CONbits.T1CKPS = 0b11;    // 1:8 Prescaler
    T1CONbits.TMR1CS = 0;       // Internal Clock
    T1CONbits.TMR1ON = 1;       // Start Timer1
    TMR1H = 0x0B;
    TMR1L = 0xDB;

    // Interrupt Enabling
    INTCONbits.TMR0IE = 1;      // Enable Timer0 Interrupt
    PIE1bits.TMR1IE = 1;        // Enable Timer1 Interrupt
    INTCONbits.PEIE = 1;        // Enable Peripheral Interrupts (REQUIRED for T1)
    INTCONbits.GIE = 1;         // Global Interrupt Enable

    while (1) {
        // Main Loop Task (LED 2 - Fast Blink)
        PORTDbits.RD0 = 1;
        __delay_ms(100);
        PORTDbits.RD0 = 0;
        __delay_ms(100);
    }
}