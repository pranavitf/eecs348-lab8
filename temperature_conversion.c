/*
 * EECS 348 Lab 8
 * Task 2: Temperature Conversion
 *
 * This program converts a temperature between Celsius, Fahrenheit,
 * and Kelvin, and provides a weather category and advisory.
 */

#include <stdio.h>
#include <ctype.h> // For toupper() to handle 'c' or 'C'

// --- Conversion Functions ---
// These functions fulfill the "function calls" requirement.

float fahrenheit_to_celsius(float f) {
    return (f - 32.0) * 5.0 / 9.0;
}

float celsius_to_fahrenheit(float c) {
    return (c * 9.0 / 5.0) + 32.0;
}

float celsius_to_kelvin(float c) {
    return c + 273.15;
}

float kelvin_to_celsius(float k) {
    return k - 273.15;
}

/**
 * @brief Prints the temperature category and weather advisory.
 * * This function uses the Celsius temperature to determine the
 * category, as specified in the lab description.
 * * @param temp_c The temperature in Celsius.
 */
void print_advisory(float temp_c) {
    if (temp_c < 0) { // Freezing
        printf("Temperature category: Freezing\n");
        printf("Weather advisory: Wear a heavy coat, gloves, and a hat.\n");
    } else if (temp_c < 10) { // Cold
        printf("Temperature category: Cold\n");
        printf("Weather advisory: Wear a jacket.\n");
    } else if (temp_c < 25) { // Comfortable
        printf("Temperature category: Comfortable\n");
        printf("Weather advisory: Enjoy the pleasant weather.\n");
    } else if (temp_c < 35) { // Hot (Using 25-35 range)
        printf("Temperature category: Hot\n");
        printf("Weather advisory: Drink lots of water!\n");
    } else { // Extreme Heat
        printf("Temperature category: Extreme Heat\n");
        printf("Weather advisory: Stay indoors and keep hydrated.\n");
    }
}

int main() {
    float temp_in, temp_c, temp_out;
    char scale_in, scale_out;
    const float ABSOLUTE_ZERO_C = -273.15;

    // 1. Get User Inputs
    printf("Enter the temperature value: ");
    if (scanf("%f", &temp_in) != 1) {
        printf("Error: Invalid input for temperature. Please enter a number.\n");
        return 1; // Exit with an error code
    }

    printf("Enter the original scale (C, F, or K): ");
    scanf(" %c", &scale_in); // Note the space to consume leading whitespace
    scale_in = toupper(scale_in); // Standardize to uppercase

    printf("Enter the scale to convert to (C, F, or K): ");
    scanf(" %c", &scale_out);
    scale_out = toupper(scale_out);

    // 2. Standardize Input to Celsius for categorization and validation
    switch (scale_in) {
        case 'C':
            temp_c = temp_in;
            break;
        case 'F':
            temp_c = fahrenheit_to_celsius(temp_in);
            break;
        case 'K':
            temp_c = kelvin_to_celsius(temp_in);
            break;
        default:
            printf("Error: Invalid original scale '%c'. Please use C, F, or K.\n", scale_in);
            return 1;
    }

    // 3. Validate Temperature (Absolute Zero)
    if (temp_c < ABSOLUTE_ZERO_C) {
        printf("Error: Temperature %.2f%c is below absolute zero (%.2f C).\n", 
               temp_in, scale_in, ABSOLUTE_ZERO_C);
        return 1;
    }

    // 4. Convert from Celsius to Target Scale
    switch (scale_out) {
        case 'C':
            temp_out = temp_c;
            break;
        case 'F':
            temp_out = celsius_to_fahrenheit(temp_c);
            break;
        case 'K':
            temp_out = celsius_to_kelvin(temp_c);
            break;
        default:
            printf("Error: Invalid target scale '%c'. Please use C, F, or K.\n", scale_out);
            return 1;
    }

    // 5. Display Results
    printf("Converted temperature: %.2f %c\n", temp_out, scale_out);
    print_advisory(temp_c); // Advisory is based on the Celsius temp

    return 0;
}