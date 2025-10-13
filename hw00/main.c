#include <stdio.h>

int main()
{
    printf("ml' nob:\n");

    long long user_input;
    char extra;
    if(scanf("%lld%c", &user_input, &extra) != 2)
    {
        printf("Neh mi'\n");
        return 0;
    }
    if(extra != '\n' && extra != ' ')
    {
        printf("bIjatlh 'e' yImev\n");
        return 0;
    }

    if(user_input < 0 || user_input > 8)
    {
        printf("Qih mi' %lld\n", user_input);
        return 0;
    }

    printf("Qapla'\n");
    switch(user_input)
    {
        case 0:
            printf("noH QapmeH wo' Qaw'lu'chugh yay chavbe'lu' 'ej wo' choqmeH may' DoHlu'chugh lujbe'lu'.\n");
            break;
        case 1:
            printf("bortaS bIr jablu'DI' reH QaQqu' nay'.\n");
            break;
        case 2:
            printf("Qu' buSHa'chugh SuvwI', batlhHa' vangchugh, qoj matlhHa'chugh, pagh ghaH SuvwI''e'.\n");
            break;
        case 3:
            printf("bISeH'eghlaH'be'chugh latlh Dara'laH'be'.\n");
            break;
        case 4:
            printf("qaStaHvIS wa' ram loS SaD Hugh SIjlaH qetbogh loD.\n");
            break;
        case 5:
            printf("Suvlu'taHvIS yapbe' HoS neH.\n");
            break;
        case 6:
            printf("Ha'DIbaH DaSop 'e' DaHechbe'chugh yIHoHQo'.\n");
            break;
        case 7:
            printf("Heghlu'meH QaQ jajvam.\n");
            break;
        case 8:
            printf("leghlaHchu'be'chugh mIn lo'laHbe' taj jej.\n");
            break;
        default:
            break;
    }
    return 0;
}