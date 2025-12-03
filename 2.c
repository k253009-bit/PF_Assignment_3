#include <stdio.h>

void calculateFuel(
        int fuel,
        int consumption,
        int recharge,
        int solarBonus,
        int planet,
        int total)
{
    if(fuel <= 0)
    {
        printf("\nMission failed! Fuel exhausted at Planet %d.\n", planet);
        return;
    }

    if(planet > total)
    {
        printf("\nMission successful! All planets visited.\n");
        return;
    }

    fuel -= consumption;

    fuel += recharge;

    if(planet % 4 == 0)
        fuel += solarBonus;

    printf("Planet %d: Fuel Remaining = %d\n", planet, fuel);
    calculateFuel(
        fuel,
        consumption,
        recharge,
        solarBonus,
        planet + 1,
        total
    );
}

int main()
{
    int fuel = 500;
    int consumption = 60;
    int recharge = 20;
    int solarBonus = 50;
    int total = 10;

    printf("SPACE MISSION SIMULATION\n\n");
    calculateFuel(
        fuel,
        consumption,
        recharge,
        solarBonus,
        1,
        total
    );

    return 0;
}
