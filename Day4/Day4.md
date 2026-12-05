# Day 4
Language: Excel

As of writing only part 1 has been completed.
To execute on your input, open the Day4.xlsx file in Excel and paste your input into A:2 in the Part1 sheet.
You may need to extend the rows down a bit if your input is longer than mine.


Summary of Formulae used:
```js
// Input
A2="rgbrgbrg"
// Indices
K1:I1=SEQUENCE(8)
// Get the substring from start to index
K2:I2=MID($A2, 1, K$1:I$1)
// replace all ? in that substring with the appropriate character from the source string, going for multiples of the substring length if needbe
T2:AA2=CONCAT(MAP(SEQUENCE(LEN(K2:I2)), LET(char_at, LAMBDA(str,i, IF(i>LEN(str), "#", MID(str, i, 1))),
    LAMBDA(i,
        LET(char, char_at(K2:I2, i),
        IF(char<>"?",
            char,
            IFERROR(
              LET(offsets, SEQUENCE(CEILING(LEN($A2)/LEN(K2), 1)-1, 1, LEN(K2:I2)+i, LEN(K2)),
              char_at($A2, INDEX(offsets, MATCH(TRUE, MAP(offsets, LAMBDA(offset, char_at($A2, offset)<>"?")), 0)))
            ),"!")
        )
    ))
)))
// repeat the substring until we are double the length of the source string (max string length was 8 in my input so that is hardcoded)
AC2:AJ2=MID(REPT(T2:AA2, CEILING(16/LEN(T2:AA2), 1)), 1, 16)
// try match the source string against the repeated substring
AL2:AS2=REGEXTEST(AC2:AJ2, SUBSTITUTE($A2, "?", "."))
// Find the index of the first cell to match
AU2=MATCH(TRUE, AL2:AS2, 0)
// Sum the indices which is the answer
Aw1=SUM(AU:AU)
```

I also included a neat display of each barcode:
![Screenshot showing barcodes being dislpayed in their colours in an excel spreadsheet](./Day4-display.png)
