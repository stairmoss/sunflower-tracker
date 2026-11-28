#ifndef CONFIG_H
#define CONFIG_H

// Digital pin assignments
#define LDR_LEFT_PIN   3  // D3: LDR 1 (Left) digital module (DO)
#define LDR_RIGHT_PIN  4  // D4: LDR 2 (Right) digital module (DO)
#define SERVO_PIN      5  // D5: Servo signal pin

// Set to HIGH if your LDR modules output HIGH when light is detected, or LOW if active-low.
#define LDR_LIGHT_DETECTED HIGH

// Servo movement limits and tuning
#define SERVO_MIN_ANGLE  0    // Minimum safe angle (degrees)
#define SERVO_MAX_ANGLE  180  // Maximum safe angle (degrees)
#define SERVO_START_POS  90   // Initial center position (degrees)
#define STEP_ANGLE       5    // Degrees to move per adjustment (avoids SG90 deadband)
#define LOOP_DELAY_MS    80   // Delay between sensor reads (ms)

// Set to -1 if the servo rotates away from the light instead of toward it
#define DIRECTION_SIGN   1

// Serial monitor baud rate
#define SERIAL_BAUD_RATE 9600

#endif // CONFIG_H
