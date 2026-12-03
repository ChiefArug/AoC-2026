import fs from 'node:fs';

const input = fs.readFileSync('./input.txt', 'utf8');

// 1
// const input = `#...#
// .....
// .....
// .....
// #...#`
// const input = `.##..
// .##.#
// .....
// #.##.
// ..##.`
// 30
// const input = `#####
// #####
// #####
// #####
// #####`

const lines = input.split('\n');
let boxes = 0;
for (let y = 0; y < lines.length; y++) {
    for (let x = 0; x < lines[y].length; x++) {
        // search for the square
        // yx   yk
        //
        // jx   jk
        const char_yx = lines[y][x];
        // find yx first
        if (char_yx === '#') {
            for (let k = x + 1; k < lines[y].length; k++) {
                const char_yk = lines[y][k];
                // then find yk
                if (char_yk === '#') {
                    // that gives us a side length
                    const sideLength = k - x;

                    // if it doesn't flow past the last line
                    const j = y + sideLength;
                    if (j < lines.length) {
                        // check if the other two corners are corners
                        const char_jk = lines[j][k]
                        const char_jx = lines[j][x];
                        if (char_jk === '#' && char_jx === '#')
                            boxes++;
                    }
                }
            }
        }
    }
}
console.log(boxes);