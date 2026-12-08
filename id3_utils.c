#include "main.h"

TagData* create_tag_data() 
{
    TagData *data = (TagData *)malloc(sizeof(TagData));
    if(data) 
    {
        data->version = NULL;
        data->title = NULL;
        data->artist = NULL;
        data->album = NULL;
        data->year = NULL;
        data->comment = NULL;
        data->genre = NULL;
        data->track = NULL;
    }
    return data;
}


void free_tag_data(TagData *data) 
{
    if(data) 
    {
        free(data->version);
        free(data->title);
        free(data->artist);
        free(data->album);
        free(data->year);
        free(data->comment);
        free(data->genre);
        free(data->track);
        free(data);
    }
}
int check_id3_tag_presence(const char *filename)
{
    FILE *fp = fopen(filename, "rb");

    if (fp == NULL)
        return 0;

    unsigned char header[10];

    // Check ID3v2 at the beginning of the file
    if (fread(header, 1, 10, fp) == 10)
    {
        if (memcmp(header, "ID3", 3) == 0)
        {
            fclose(fp);

            switch (header[3])
            {
                case 2: return 3;
                case 3: return 4;
                case 4: return 5;
                default: return 0;
            }
        }
    }

    // Check ID3v1 at the end of the file
    unsigned char tag[128];

    if (fseek(fp, -128, SEEK_END) == 0)
    {
        if (fread(tag, 1, 128, fp) == 128)
        {
            if (memcmp(tag, "TAG", 3) == 0)
            {
                fclose(fp);

                if (tag[125] == 0 && tag[126] != 0)
                    return 2;

                return 1;
            }
        }
    }

    fclose(fp);
    return 0;
}