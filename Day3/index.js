import fs from 'node:fs';

const input = fs.readFileSync('./input.txt', 'utf8');

// 1
// const input = `#...#
// .....
// .....
// .....
// #...#`
// const input = `.#...
// ....#
// .....
// #....
// ...#.`
// const input = `#.###
// .##.#
// ##.##
// .#.#.
// .##.#`
// const input = `#######
// #######
// #######
// #######
// #######
// #######
// #######`

const lines = input.split('\n');
let boxes = 0;
for (let y = 0; y < lines.length; y++) {
    for (let x = 0; x < lines[y].length; x++) {
        // search for the square
        //   [y,x]
        //        [y+j,x+k]
        //
        // f
        //       e
        const char_yx = lines[y][x];
        // find yx first
        if (char_yx === '#') {
            for (let k = 1; (x + k) < lines[y].length; k++) {
                for (let j = 0; (y + j) < lines[y].length; j++) {

                    const char_jk = lines[y + j][x + k];
                    if (char_jk === '#') {
                        // that gives us a side delta of [j, k]
                        const e_x = x + k - j;
                        const e_y = y + j + k;

                        const f_x = x - j;
                        const f_y = y + k;

                        if (e_y >= 0 && e_y < lines.length && e_x >= 0 && e_x < lines[e_y].length && f_y >= 0 && f_y < lines.length && f_x >= 0 && f_x < lines[f_y].length) {
                            const char_e = lines[e_y][e_x];
                            const char_f = lines[f_y][f_x];
                            if (char_e === '#' && char_f === '#')
                                boxes++;
                        }
                    }
                }
            }
        }
    }
}
console.log(boxes);