VAR a,b,c,i,sum,temp : INTEGER;

BEGIN
READ(a,b,c);

sum = a+b*c;

temp = -(a+b);

WRITE(sum,temp);

FOR i = 1 TO 10 DO
temp = temp+i;
sum = sum-temp*2;
WRITE(sum,temp);
END_FOR;

c = (a+b)*(temp-3);

WRITE(a,b,c,sum,temp,i);
END