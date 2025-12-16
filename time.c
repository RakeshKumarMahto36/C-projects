#include<stdio.h>
#include<time.h>

int main(){
    time_t now=time(NULL);
    printf("%ld",now);
    char* a=ctime(&now);
    printf("\n%s",a);
    struct tm* gm=gmtime(&now);
    printf("\nsec:%d",gm->tm_sec);
    printf("\nmin:%d",gm->tm_min);
    printf("\nhour:%d",gm->tm_hour);
    printf("\nday:%d",gm->tm_mday);
    printf("\nmonth:%d",gm->tm_mon);
    printf("\nyear:%d",gm->tm_year);
    printf("\nweek day:%d",gm->tm_wday);
    printf("\nyear day:%d",gm->tm_yday);
    printf("\nisddt:%d",gm->tm_isdst);
    struct tm* lt=localtime(&now);
    printf("\n\n\nsec:%d",lt->tm_sec);
    printf("\nmin:%d",lt->tm_min);
    printf("\nhour:%d",lt->tm_hour);
    printf("\nday:%d",lt->tm_mday);
    printf("\nmonth:%d",lt->tm_mon);
    printf("\nyear:%d",lt->tm_year);
    printf("\nweek day:%d",lt->tm_wday);
    printf("\nyear day:%d",lt->tm_yday);
    printf("\nisddt:%d",lt->tm_isdst);
    char* str=asctime(lt);
    printf("\n%s",str);
    return 0;
}