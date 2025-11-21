#include <stdio.h>

int main() {
    int aqi[7];
    int i, max, min;
    float sum = 0, avg;

    // Input AQI for 7 days
    printf("Enter AQI values for 7 days:\n");
    for(i = 0; i < 7; i++) {
        printf("Day %d: ", i + 1);
        scanf("%d", &aqi[i]);
        sum += aqi[i];
    }

    // Initialize max/min
    max = min = aqi[0];

    // Display category for each day
    printf("\n--- AQI HEALTH CATEGORY ---\n");
    for(i = 0; i < 7; i++) {
        printf("Day %d (AQI %d): ", i + 1, aqi[i]);

        // Using switch-case by grouping ranges
        switch(aqi[i] / 50) {
            case 0:  printf("Good\n"); break;           // 0–50
            case 1:  printf("Moderate\n"); break;        // 51–100
            case 2:
            case 3:  printf("Unhealthy for Sensitive Groups\n"); break; // 101–150
            case 4:
            case 5:  printf("Unhealthy\n"); break;       // 151–200
            case 6:
            case 7:  printf("Very Unhealthy\n"); break;  // 201–300
            default: printf("Hazardous\n"); break;       // 300+
        }

        // Track max and min
        if(aqi[i] > max) max = aqi[i];
        if(aqi[i] < min) min = aqi[i];
    }

    // Average AQI
    avg = sum / 7.0;

    // Trend check
    int trendIncreasing = 1;
    int trendDecreasing = 1;

    for(i = 1; i < 7; i++) {
        if(aqi[i] > aqi[i - 1]) trendDecreasing = 0;
        if(aqi[i] < aqi[i - 1]) trendIncreasing = 0;
    }

    printf("\n--- WEEKLY REPORT ---\n");
    printf("Highest AQI: %d\n", max);
    printf("Lowest AQI: %d\n", min);
    printf("Average AQI: %.2f\n", avg);

    printf("Trend: ");
    if(trendIncreasing) printf("Pollution Increasing\n");
    else if(trendDecreasing) printf("Pollution Decreasing\n");
    else printf("Fluctuating\n");

    // Final Health Suggestion
    printf("\n--- HEALTH ALERT ---\n");
    if(avg <= 50)
        printf("Air quality is safe. Enjoy outdoor activities!\n");
    else if(avg <= 100)
        printf("Air quality is okay but be cautious if you're sensitive.\n");
    else if(avg <= 150)
        printf("Limit long outdoor exposure.\n");
    else if(avg <= 200)
        printf("Avoid strenuous outdoor activities.\n");
    else if(avg <= 300)
        printf("Stay indoors as much as possible.\n");
    else
        printf("Severe pollution—avoid going outside.\n");

    return 0;
}
