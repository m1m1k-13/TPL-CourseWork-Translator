VAR a,b,i,temp,sum : INTEGER;

BEGIN
    READ(a,b);

    temp = -(a+b*3);
    WRITE(temp);

    sum = 0;
    FOR i = 1 TO 11 DO
        sum = sum+i;
        WRITE(i,sum);
    END_FOR;
END