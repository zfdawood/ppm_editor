compile using `gcc ppmcvt.c pbm.c pbm_aux.c -o editor` or use an alternate c compiler and substitute gcc for its command 

run using  `./editor <input_file>.ppm \[-b | -g MAX GREYSCALE VALUE < 65,537 | -i "red"|"green"|"blue" | -r "red"|"green"|"blue" | -s | -m | -t | -n\] -o OUTPUTFILE`

here -b returns a bitmap version of the input ppm file, -g returns a greyscale version, -i isolates either the red, green, or blue channel, -r removes the corresponding channel, -s makes the image sepia, -m mirrors it, -t makes a smaller thumbnail version, and -n tiles the image.  
