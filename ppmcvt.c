/* THIS CODE WAS MY OWN WORK, IT WAS WRITTEN WITHOUT CONSULTING ANY
SOURCES OUTSIDE OF THOSE APPROVED BY THE INSTRUCTOR. Zachariah Dawood */
#include "pbm.h"
#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <string.h>

// alias output types for readibility
#define PBM 1
#define PGM 2
#define PPM 3

PBMImage* bitmap(PPMImage*);
PGMImage* grayscale(PPMImage*, unsigned int);
PPMImage* rem(PPMImage*, char);
PPMImage* isolate(PPMImage*, char);
PPMImage* sepia(PPMImage*);
PPMImage* mirror(PPMImage*);
PPMImage* thumbnail(PPMImage*, char);
PPMImage* tile(PPMImage*, char);
void multipleTransformations(void);

int main( int argc, char *argv[] )
{   
    // outputtype keeps track of which write function gets called at the end of the program
    // and doubles as a way to check if a transformation has been applied (since a transform being called
    // will result in outputtype changing from 0).
    // arg is a variable to story the results of getopt
    char arg, outputtype = 0;
    // if, after all options are exhausted, optind is equal to argc, that means that 
    // there was not a final argument provided since if there was, it would be be 
    // the one at argv[optind], and for that to work, optind would have to be less than argc since 
    // argc is the length of argv
    while((arg = getopt(argc, argv, "bg:i:r:smt:n:o:")) != -1);
    if(argc == optind){
        fprintf(stderr, "Error: No input file specified\n");
        return 1;
    }
    // reset optind so that all options are processed again 
    optind = 1;
    // read the input image as the last argument in the list
    PPMImage* image = read_ppmfile(argv[argc - 1]);
    // variables to keep track of the name of the file to output to and hold the pointer to the
    // adjusted image
    char* outputfilename = NULL;
    PPMImage* outputppm = NULL;
    PGMImage* outputpgm = NULL;
    PBMImage* outputpbm = NULL;
    // loop until the options are exhaused (or one of the error statements are hit), 
    // this leads to a switch statement that performs the action corresponding to the argument
    while((arg = getopt(argc, argv, "bg:i:r:smt:n:o:")) != -1){
        switch (arg){
        case 'g':
            // in some cases, the switch statement wouldn't work unless there was a random semicolon at the
            // beginning to act as a statement
            ;
            // if outputtype is not zero (that is, if a transformation has been applied), 
            // cass the multipleTransformations function that throws an error and exits the 
            // program
            if(outputtype) multipleTransformations();
            // exit the program with an error if the optarg is greater than what it should be
            if(strtol(optarg, NULL, 10) >= 65536){
                fprintf(stderr, "Error: Invalid max grayscale pixel value: %s; must be less than 65,536\n", optarg);
                return 1;
            }
            // sets the outputpgm variable from earlier to a concrete value and specifies an outputtype
            // most of the switch cases end this (self-explanatory) way to prepare for being written at the end
            outputpgm = grayscale(image, strtol(optarg, NULL, 10));
            outputtype = PGM;
            break;
        case 'r':
            ;
            if(outputtype) multipleTransformations();
            // exit if the optarg isn't one of the correct values
            if(strcmp(optarg, "red") != 0 && strcmp(optarg, "blue") != 0 && strcmp(optarg, "green") != 0) {
                fprintf(stderr, "Error: Invalid channel specification: (%s); should be 'red', 'green', or 'blue'\n", optarg);
                return 1;
            }
            // for this transform and isolate, a switch statement is used with the first letter of 
            // the optarg to remove the correct channel (with red being the 0th channel, green being the 
            // 1st, and blue being the 2nd).
            switch(optarg[0])
            {
                case 'r':
                    outputppm = rem(image, 0);
                    break;
                case 'g':
                    outputppm = rem(image, 1);
                    break;
                case 'b':
                    outputppm = rem(image, 2);
                    break;
            }
            outputtype = PPM;
            break;
        case 'i':
            if(outputtype) multipleTransformations();
            if(strcmp(optarg, "red") != 0 && strcmp(optarg, "blue") != 0 && strcmp(optarg, "green") != 0) {
                fprintf(stderr, "Error: Invalid channel specification: (%s); should be 'red', 'green', or 'blue'\n", optarg);
                return 1;
            }
            switch(optarg[0])
            {
                case 'r':
                    outputppm = isolate(image, 0);
                    break;
                case 'g':
                    outputppm = isolate(image, 1);
                    break;
                case 'b':
                    outputppm = isolate(image, 2);
                    break;
            }
            outputtype = PPM;
            break;
        case 's':
            ;
            if(outputtype) multipleTransformations();
            outputppm = sepia(image);
            outputtype = PPM;
            break;
        case 'm':
            ;
            if(outputtype) multipleTransformations();
            outputppm = mirror(image);
            outputtype = PPM;
            break;
        case 't':
            ;
            if(outputtype) multipleTransformations();
            // throw an error and exit the program if the argument is out of the expected range
            if(strtol(optarg, NULL, 10) > 8 || strtol(optarg, NULL, 10) < 1){
                fprintf(stderr, "Error: Invalid scale factor: %d; must be 1-8\n", (int) strtol(optarg, NULL, 10));
                return 1;
            }
            outputppm = thumbnail(image, (char) strtol(optarg, NULL, 10));
            outputtype = PPM;
            break;
        case 'n':
            ;
            if(outputtype) multipleTransformations();
            if(strtol(optarg, NULL, 10) > 8 || strtol(optarg, NULL, 10) < 1){
                fprintf(stderr, "Error: Invalid scale factor: %d; must be 1-8\n", (int) strtol(optarg, NULL, 10));
                return 1;
            }
            outputppm = tile(image, (char) strtol(optarg, NULL, 10));
            outputtype = PPM;
            break;
        case 'b':
            ;
            if(outputtype) multipleTransformations();
            outputpbm = bitmap(image);
            outputtype = PBM;
            break;
        case 'o':
            ;
            // rewrite the string specifying the output file into outputfile name
            // where the while loop tracks the size of array needed to hold all the characters
            // and the for loop below copies them from optarg to outputfilename
            int i = 0;
            while(optarg[i++] != '\0');
            outputfilename = (char*) malloc(i * sizeof(char));
            for(int j = 0; j < i; j++){
                outputfilename[j] = optarg[j];
            }
            break;
        case '?':
            ;
            // throw an error and exit the program if an unexpected argument is provided
            fprintf(stderr, "Useage: ppmcvt [-bgirsmtno] [FILE]\n");
            return 1;
        case ':':
            ;
            // throw an error and exit the program if an argument is not provided when needed
            fprintf(stderr, "Useage: ppmcvt [-bgirsmtno] [FILE]\n");
            return 1;
        }
    }
    // if no -o argument was provided, throw an error indicating that no output file was 
    // specified and exit the program
    if(outputfilename == NULL){
        fprintf(stderr, "Error: No output file specified \n");
        return 1;
    }
    // if no transform was specified, outputtype is 0 and apply the default bitmap
    if(!outputtype){
            outputpbm = bitmap(image);
            outputtype = PBM;
        }
    // call the appropriate write and delete functions based on the transform specified
    switch(outputtype)
    {
        case PBM:
            write_pbmfile(outputpbm, outputfilename);
            del_pbmimage(outputpbm);
            break;
        case PGM:
            write_pgmfile(outputpgm, outputfilename);
            del_pgmimage(outputpgm);
            break;
        case PPM:
            write_ppmfile(outputppm, outputfilename);
            del_ppmimage(outputppm);
            break;
    }
    free(outputfilename);
    return 0;
}

PBMImage* bitmap(PPMImage* image){
    // creates a new PBMImage with the same dimensions of the input image and fills it as specified in the assignment page - based on 
    // whether the average of its channels was less than half the max value of the image.
    PBMImage* bitmap = new_pbmimage(image -> width, image -> height);
    // loop through every combination of horizontal and vertical pixel via these two loops
    for(int i = 0; i < bitmap -> height; i++){
        for(int j = 0; j < bitmap -> width; j++){
            float rgbsum = (float) image -> pixmap[0][i][j] + image -> pixmap[1][i][j] + image -> pixmap[2][i][j];
            bitmap -> pixmap[i][j] = (rgbsum / 3) < ( ((float) image -> max) / 2); 
        }
    }
    // delete the original, which is no longer to be used and return the bitmap
    del_ppmimage(image);
    return bitmap;
}

PGMImage* grayscale(PPMImage* image, unsigned int maxgray){
    // create a new PGMImage with the same height and width as the input image with a max gray value as
    // used-specified. Then calculate the values of the pixels based on the formula - divide the average of
    // the three corresponding pixels by the max value of the image and multiply by the max gray value for
    // all pixels
    PGMImage* grayscale = new_pgmimage(image -> width, image -> height, maxgray);
    for(int i = 0; i < grayscale -> height; i++){
        for(int j = 0; j < grayscale -> width; j++){
            float rgbsum = (float) image -> pixmap[0][i][j] + image -> pixmap[1][i][j] + image -> pixmap[2][i][j];
            grayscale -> pixmap[i][j] = rgbsum / (3 * image -> max) * maxgray;
        }
    }
    del_ppmimage(image);
    return grayscale;
}

PPMImage* rem(PPMImage* image, char color){
    // set the input image's specified color to remove to 0 by iterating through every pixel in that channel and
    // assigning zero to them where color comes from the argument given to this function from the switch statement
    for(int i = 0; i < image -> height; i++){
        for(int j = 0; j < image -> width; j++){
            image -> pixmap[color][i][j] = 0;
        }
    }
    return image;
}

PPMImage* isolate(PPMImage* image, char color){
    // similar to rem except it loops through the channels as well as horizontal and vertical axes
    // when the outermost loop encounters the channel to isolate, skip it. Otherwise, assign all values to
    // zero
    for(int i = 0; i < 3; i++){
        if(color == i) continue;
        for(int j = 0; j < image -> height; j++){
            for(int k = 0; k < image -> width; k++){
                image -> pixmap[i][j][k] = 0;
            }
        }
    }
    return image;
}

PPMImage* sepia(PPMImage* image){
    // create a new image to hold the newly-sepia'd version of the image and apply the transformation as 
    // prescribed in the assignment. The new red pixel is 0.393 times the old red pixel plus 0.769 times the 
    // old green pixel and 0.189 times the old green pixel and so on.
    PPMImage* sepiaim = new_ppmimage(image -> width, image -> height, image -> max);
    for(int i = 0; i < image -> height; i++){
        for(int j = 0; j < image -> width; j++){
            sepiaim -> pixmap[0][i][j] = 0.393 * ((float) image -> pixmap[0][i][j]) + 0.769 * ((float) image -> pixmap[1][i][j]) + 0.189 * ((float) image -> pixmap[2][i][j]);
        }
    }
    for(int i = 0; i < image -> height; i++){
        for(int j = 0; j < image -> width; j++){
            sepiaim -> pixmap[1][i][j] = 0.349 * ((float) image -> pixmap[0][i][j]) + 0.686 * ((float) image -> pixmap[1][i][j]) + 0.168 * ((float) image -> pixmap[2][i][j]);
        }
    }
    for(int i = 0; i < image -> height; i++){
        for(int j = 0; j < image -> width; j++){
            sepiaim -> pixmap[2][i][j] = 0.272 * ((float) image -> pixmap[0][i][j]) + 0.534 * ((float) image -> pixmap[1][i][j]) + 0.131 * ((float) image -> pixmap[2][i][j]);
        }
    }
    del_ppmimage(image);
    return sepiaim;
}

PPMImage* mirror(PPMImage* image){
    // for each channel, go from the 0th to the width / 2 - 1th column and copy it to the 
    // corresponding column counting from the end (eg the 0th column gets mapped to the width - 1st column), the
    // 1st col gets mapped to the width - 2th.
    // to show the second loop going from 0 to width / 2 - 1 is the correct way to go about it, consider the case when
    // width is even (eg width = 2*hw). Then going from 0 to hw - 1 means that hw columns are original columns and therefore 
    // hw columns are mirrored versions of those columns. In the case where width is odd (width = 2*hw + 1), going from
    // 0 to hw - 1 means that hw cols are mirrored (the 0th to hw - 1 cols and the hw + 1 to width - 1) cols and the hw'th col
    // remains the same but that column is the same regardless of mirroring
    for(int i = 0; i < 3; i++){
        for(int w = 0; w < image -> width / 2; w++){
            for(int h = 0; h < image -> height; h++){
                image -> pixmap[i][h][image -> width - 1 - w] = image -> pixmap[i][h][w];
            }
        }
    }
    return image;
}

PPMImage* thumbnail(PPMImage* image, char scale){
    // determine the new height and new width by simply counting the number of times that
    // scale can be added to 0 before it exceeds the height and width of the original image 
    // every 0 + n*scale point that is hit will become a value that is kept when the thumbnail is taken.
    // this is done for both the height and width, essentially counting the number of times 
    // scale can be added before you go out of bounds
    unsigned int newheight = 0, newwidth = 0, count = 0;
    while(count + scale <= image -> height - 1){
        count += scale;
        newheight++;
    }
    count = 0;
    while(count + scale <= image -> width - 1){
        count += scale;
        newwidth++;
    }
    // the new widths and new heights have to have 1 added to them to account for the beginning
    // (0,0) element that was not counted above.
    PPMImage* thumbnailimage = new_ppmimage(newwidth + 1, newheight + 1, image -> max);
    // for every channel, go through the original image and add the scaleth pixel to the thumbnail image
    // where the pixel in the thumbnail image are kept track of with i and j, the latter of which gets incremented
    // every time a new pixel is added until that row is exhaused, in which case i is incremented to start on the 
    // next row (that corresponds to the h + scaleth row in the original image) and the process is repeated. When switching channels,
    // both i and j are reset to 0
    int i = 0, j = 0;
    for(int k = 0; k < 3; k++){
        for(int h = 0; h < image -> height; h += scale){
            for(int w = 0; w < image -> width; w += scale){ 
                thumbnailimage -> pixmap[k][i][j++] = image -> pixmap[k][h][w];
            }
            j = 0;
            i++;
        }
        i = j = 0;
    }
    del_ppmimage(image);
    return thumbnailimage;
}

PPMImage* tile(PPMImage* image, char scale){
    // find the thumbnail of the image to use as a template for the tiled image since it will appear n^2 times
    PPMImage* template = thumbnail(image, scale);
    // create the tiled image with dimensions equal to the scale times the dimensions of the template so they will fit 
    // with no extra space.
    PPMImage* tiledimage = new_ppmimage(template -> width * scale, template -> height * scale, template -> max);
    // sorry linus torvalds
    // ok this looks worse than it is. The elements of the template image are copied to 
    // the tiledimage the appropriate number of times and it does that by copying the first template -> width by 
    // template -> height block for all three channels and incrementing w by template -> width to serve as an offset so
    // the second tiled thumbnail to the right of the first (if that exists) has the same elements as the template image
    // just shifted to the right by template -> width. This is repeated for as many times as needed to fill the first row of
    // tiled images with the thumbnails. From there, the height gets offset by template -> height and w resets to 0 so the second row gets its own
    // first thumbnail and then the rest of the row fills as w is increased. This repeats until all spaces are filled.
    for(int h = 0; h < tiledimage -> height; h += template -> height){
        for(int w = 0; w < tiledimage -> width; w += template -> width){
            for(int channel = 0; channel < 3; channel++){
                for(int i = 0; i < template -> height; i++){
                    for(int j = 0; j < template -> width; j++){
                        tiledimage -> pixmap[channel][i + h][j + w] = template -> pixmap[channel][i][j]; 
                    }
                }
            }
        }
    } 
    // image was deleted when thumbnail was called
    del_ppmimage(template);
    return tiledimage;
}

// throw an error indicating that multiple transformations were specified and exit the program
void multipleTransformations(void){
    fprintf(stderr, "Error: Multiple transformations specified\n");
    exit(1);
}