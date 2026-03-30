#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef uint8_t BYTE;

int main(int argc, char *argv[])
{
    // Ensure proper usage
    if (argc != 2)
    {
        printf("Usage: ./recover image\n");
        return 1;
    }

    // Open input file
    FILE *inptr = fopen(argv[1], "r");
    if (inptr == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    BYTE buffer[512];

    FILE *outptr = NULL;

    int file_count = 0;

    char filename[8];

    // Read file block by block
    while (fread(buffer, 1, 512, inptr) == 512)
    {
        // Check if it's a JPEG header
        if (buffer[0] == 0xff &&
            buffer[1] == 0xd8 &&
            buffer[2] == 0xff &&
            (buffer[3] & 0xf0) == 0xe0)
        {
            // Close previous file if open
            if (outptr != NULL)
            {
                fclose(outptr);
            }

            // Create new filename
            sprintf(filename, "%03i.jpg", file_count);

            // Open new file
            outptr = fopen(filename, "w");

            file_count++;
        }

        // Write block if file is open
        if (outptr != NULL)
        {
            fwrite(buffer, 1, 512, outptr);
        }
    }

    // Close files
    if (outptr != NULL)
    {
        fclose(outptr);
    }

    fclose(inptr);

    return 0;
}