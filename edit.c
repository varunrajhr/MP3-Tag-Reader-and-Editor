#include "mp3tag.h"

void edit_tag(TagInfo *taginfo, char *argv[])
{
    if(*taginfo->version == '2')
    {
        uint offset;
        int i;
        for(i = 0; i < options_len; i++)
        {
            if(strcmp(argv[2], options[i]) == 0)
            {
                if(i == 4)
                    offset = (taginfo->COMMcont - taginfo->header_buffer);
                else
                    offset = (taginfo->IDs_content[i] - taginfo->header_buffer);
                break;
            }  
        }
        if(taginfo->version[2] == '2')
            offset -= 4;
        else
            offset -= 7;

        if(*taginfo->IDs_content[i] == '\0')
        {
            printf("%s frame id is not present in this file!\n", IDs[i]);
            char choice;
            printf("Do you want to add this frame? (y/n): ");
            scanf(" %c", &choice);
            if(choice != 'y')
                return;
            
            int flag = 0;
            if(taginfo->version[2] == '2')
                flag = 1;

            uint remaining_byte_size = taginfo->header_size  - 10;
            char *remaining_bytes = malloc(remaining_byte_size);
            memcpy(remaining_bytes, &taginfo->header_buffer[10], remaining_byte_size);

            uint new_frame_size = strlen(argv[3]) + 1;

            if(i==4)
            {
                if(flag)
                    new_frame_size += 6;
                else
                    new_frame_size += 4;
            }

            offset = 10;

            uint new_header_buffer_size = 10 + new_frame_size;
            if(flag)
                new_header_buffer_size += 6;
            else
                new_header_buffer_size += 10;

            taginfo->header_buffer = realloc(taginfo->header_buffer, new_header_buffer_size);

            uint new_header_size = taginfo->header_size + new_frame_size - 10;
            if(flag)
            {
                for(int j = 0; j < 3; j++)
                    taginfo->header_buffer[offset+j] = IDs2[i][j];

                offset += 3;

                taginfo->header_buffer[offset] = (char)(((new_frame_size) >> 16) & ((1<<8)-1));
                taginfo->header_buffer[offset+1] = (char)(((new_frame_size) >> 8) & ((1<<8)-1));
                taginfo->header_buffer[offset+2] = (char)((new_frame_size) & ((1<<8)-1));

                offset += 3;

                taginfo->header_buffer[offset] = 0;

                offset++;
                new_header_size += 6;
            }
            else
            {
                for(int j = 0; j < 4; j++)
                    taginfo->header_buffer[offset+j] = IDs[i][j];

                offset += 4;

                if(taginfo->version[2] == '3')
                {
                    taginfo->header_buffer[offset] = (char)(((new_frame_size) >> 24) & ((1<<8)-1));
                    taginfo->header_buffer[offset+1] = (char)(((new_frame_size) >> 16) & ((1<<8)-1));
                    taginfo->header_buffer[offset+2] = (char)(((new_frame_size) >> 8) & ((1<<8)-1));
                    taginfo->header_buffer[offset+3] = (char)((new_frame_size) & ((1<<8)-1));
                }
                else
                {
                    taginfo->header_buffer[offset] = (char)((new_frame_size)>>21) & 0x7F;
                    taginfo->header_buffer[offset+1] = (char)((new_frame_size)>>14) & 0x7F;
                    taginfo->header_buffer[offset+2] = (char)((new_frame_size)>>7) & 0x7F;
                    taginfo->header_buffer[offset+3] = (char)(new_frame_size) & 0x7F;
                }
                offset += 4;

                taginfo->header_buffer[offset] = 0;
                taginfo->header_buffer[offset+1] = 0;
                taginfo->header_buffer[offset+2] = 0;

                offset += 3;

                new_header_size += 10;
            }

            taginfo->header_buffer[6] = (char)((new_header_size)>>21) & 0x7F;
            taginfo->header_buffer[7] = (char)((new_header_size)>>14) & 0x7F;
            taginfo->header_buffer[8] = (char)((new_header_size)>>7) & 0x7F;
            taginfo->header_buffer[9] = (char)(new_header_size) & 0x7F;

            if(i == 4)
            {
                taginfo->header_buffer[offset] = 'e';
                taginfo->header_buffer[offset+1] = 'n';
                taginfo->header_buffer[offset+2] = 'g';
                taginfo->header_buffer[offset+3] = 0;
                offset += 4;
                new_frame_size -= 4;
            }

            for(int j = 0; j < new_frame_size - 1; j++)
                taginfo->header_buffer[offset+j] = argv[3][j];                

            FILE *fr = fopen(argv[4], "r");

            fseek(fr, 0, SEEK_END);

            uint remaining_file_size = ftell(fr) - (taginfo->header_size);

            char *remaining_file = malloc(remaining_file_size);

            fseek(fr, taginfo->header_size, SEEK_SET);

            fread(remaining_file, 1, remaining_file_size, fr);

            fclose(fr);

            FILE *fw = fopen(argv[4], "w");

            fwrite(taginfo->header_buffer, 1, new_header_buffer_size, fw);

            fwrite(remaining_bytes, 1, remaining_byte_size, fw);

            fwrite(remaining_file, 1, remaining_file_size, fw);

            fclose(fw);
        }
        else
        {
            char *new_value = argv[3];
            uint len_new_value = strlen(new_value) + 1;

            uint comm_extra_len = 0;
            if(i == 4)
                comm_extra_len += taginfo->IDs_content[4] - taginfo->COMMcont;

            int flag = 0;
            if(taginfo->version[2] == '2')
                flag = 1;
            
            if(flag)
            {
                taginfo->header_buffer[offset] = (char)(((len_new_value + comm_extra_len) >> 16) & ((1<<8)-1));
                taginfo->header_buffer[offset+1] = (char)(((len_new_value + comm_extra_len) >> 8) & ((1<<8)-1));
                taginfo->header_buffer[offset+2] = (char)(((len_new_value + comm_extra_len)) & ((1<<8)-1));
                offset += 4;
            }
            else
            {
                if(taginfo->version[2] == '3')
                {
                    taginfo->header_buffer[offset] = (char)(((len_new_value + comm_extra_len) >> 24) & ((1<<8)-1));
                    taginfo->header_buffer[offset+1] = (char)(((len_new_value + comm_extra_len) >> 16) & ((1<<8)-1));
                    taginfo->header_buffer[offset+2] = (char)(((len_new_value + comm_extra_len) >> 8) & ((1<<8)-1));
                    taginfo->header_buffer[offset+3] = (char)((len_new_value + comm_extra_len) & ((1<<8)-1));
                }
                else
                {
                    taginfo->header_buffer[offset] = (char)(((len_new_value + comm_extra_len) >> 21) & ((1<<7)-1));
                    taginfo->header_buffer[offset+1] = (char)(((len_new_value + comm_extra_len) >> 14) & ((1<<7)-1));
                    taginfo->header_buffer[offset+2] = (char)(((len_new_value + comm_extra_len) >> 7) & ((1<<7)-1));
                    taginfo->header_buffer[offset+3] = (char)((len_new_value + comm_extra_len) & ((1<<7)-1));
                }
                offset += 7;
            }

            if(i == 4)
                while(taginfo->header_buffer[offset++] != 0);

            uint remaining_header_bytes_len = taginfo->header_size - (offset + taginfo->IDs_content_size[i]);
            char *remaining_header_bytes = malloc(remaining_header_bytes_len);
            memcpy(remaining_header_bytes, &taginfo->header_buffer[(taginfo->IDs_content[i] - taginfo->header_buffer) + taginfo->IDs_content_size[i]], remaining_header_bytes_len);

            uint modified_header_len = offset - 1 + len_new_value;

            taginfo->header_buffer = realloc(taginfo->header_buffer, modified_header_len);

            for(int i = 0; i < len_new_value; i++)    
                taginfo->header_buffer[offset+i] = new_value[i];

            uint new_header_size = modified_header_len + remaining_header_bytes_len;

            taginfo->header_buffer[6] = (char)((new_header_size-10)>>21) & 0x7F;
            taginfo->header_buffer[7] = (char)((new_header_size-10)>>14) & 0x7F;
            taginfo->header_buffer[8] = (char)((new_header_size-10)>>7) & 0x7F;
            taginfo->header_buffer[9] = (char)(new_header_size-10) & 0x7F;

            FILE *fr = fopen(argv[4], "r");
            
            fseek(fr, 0 , SEEK_END);
            uint file_size = ftell(fr);

            char *remaining_file_buffer = malloc(file_size - new_header_size);
            rewind(fr);

            fseek(fr, taginfo->header_size, SEEK_SET);
            fread(remaining_file_buffer, 1, file_size - new_header_size, fr);

            fclose(fr);

            FILE *fw = fopen(argv[4], "w");

            fwrite(taginfo->header_buffer, 1, modified_header_len, fw);
            fwrite(remaining_header_bytes, 1, remaining_header_bytes_len, fw);
            fwrite(remaining_file_buffer, 1, file_size - new_header_size, fr);

            free(remaining_header_bytes);
            free(remaining_file_buffer);

            fclose(fw);
        }
    }
    else if(*taginfo->version == '1')
    {
        int offset = 0;
        for(int i = 0; i < options_len; i++)
        {
            if(strcmp(argv[2], options[i]) == 0)
            {
                if(i !=5 && strlen(argv[3]) > v1sizes[i])
                {
                    printf("Value length exceeds max length!\n");
                    return;
                }
                if(i == 3)
                {
                    for(int j = 0; j < strlen(argv[3]); j++)
                        if(isdigit(argv[3][j]) == 0)
                        {
                            printf("Enter only numbers for year!\n");
                            return;
                        }
                }
                if(i == 5)
                {
                    for(int j = 0; j < strlen(argv[3]); j++)
                        if(isdigit(argv[3][j]) == 0)
                        {
                            printf("Enter only numbers for genre!\n");
                            return;
                        }
                    uint new_genre_num = atoi(argv[3]);
                    if(new_genre_num > 255)
                    {
                        printf("Enter numbers between 0 and 255 only!\n");
                        return;
                    }
                    taginfo->header_buffer[offset] = (char)new_genre_num;
                }
                else
                {
                    for(int j = 0; j < strlen(argv[3]); j++)
                        taginfo->header_buffer[offset+j] = *(argv[3]+j);
                    for(int j = strlen(argv[3]); j < v1sizes[i]-strlen(argv[3]); j++)
                        taginfo->header_buffer[offset+j] = 0;
                }
                break;
            }
            offset += v1sizes[i];
        }

        FILE *fr = fopen(argv[4], "r");

        fseek(fr, 0, SEEK_END);
        uint file_size = ftell(fr);

        char *file_buffer = malloc(file_size);
        rewind(fr);
        fread(file_buffer, 1, file_size-125, fr);

        fclose(fr);

        memcpy(&file_buffer[file_size-125], taginfo->header_buffer, 125);
        
        FILE *fw = fopen(argv[4], "w");

        fwrite(file_buffer, 1, file_size, fw);

        fclose(fw);

        free(file_buffer);
    } 
}

void replace_image(TagInfo *taginfo, char *argv[])
{
    if(taginfo->version[0] == '1')
    {
        printf("Incompatible, ID3v1 version!\n");
        return;
    }
    
    char *old_header_buffer_ptr = taginfo->header_buffer;

    FILE *fI = fopen(argv[3], "r");

    fseek(fI, 0, SEEK_END);

    uint new_image_size = ftell(fI);

    char *extension = argv[3];
    while(*extension++ != '.');

    uint new_APIC_frame_content_size;
    if(taginfo->version[2] == '2')
        new_APIC_frame_content_size = new_image_size + 6;
    else
        new_APIC_frame_content_size = new_image_size + strlen(extension) + 10;

    int offset = 10;

    if(taginfo->IDs_content_size[6] == 0)
    {
        char choice;
        printf("APIC frame is not present!\n");
        printf("Do you want to add PIC frame? (y/n): ");
        scanf(" %c", &choice);

        if(choice != 'y')
            return;
            
        taginfo->header_buffer = realloc(taginfo->header_buffer, 35);
        if(taginfo->version[2] != '2')
        {
            taginfo->header_buffer[offset] = 'A';
            taginfo->header_buffer[offset+1] = 'P';
            taginfo->header_buffer[offset+2] = 'I';
            taginfo->header_buffer[offset+3] = 'C';
            offset += 4;
        }
        else
        {
            taginfo->header_buffer[offset] = 'P';
            taginfo->header_buffer[offset+1] = 'I';
            taginfo->header_buffer[offset+2] = 'C';
            offset += 3;
        }
    }
    else
    {
        if(taginfo->version[2] == '2')
            offset = (taginfo->IDs_content[6] - taginfo->header_buffer) - 4;
        else
            offset = (taginfo->IDs_content[6] - taginfo->header_buffer) - 7;
    }

    if(taginfo->version[2] == '4')
    {
        taginfo->header_buffer[offset] = (char)((new_APIC_frame_content_size >> 21) & 0x7F);
        taginfo->header_buffer[offset+1] = (char)((new_APIC_frame_content_size >> 14) & 0x7F);
        taginfo->header_buffer[offset+2] = (char)((new_APIC_frame_content_size >> 7) & 0x7F);
        taginfo->header_buffer[offset+3] = (char)((new_APIC_frame_content_size) & 0xFF);
        offset += 4;
    }
    else if(taginfo->version[2] == '2')
    {
        taginfo->header_buffer[offset] = (char)((new_APIC_frame_content_size >> 16) & 0xFF);
        taginfo->header_buffer[offset+1] = (char)((new_APIC_frame_content_size >> 8) & 0xFF);
        taginfo->header_buffer[offset+2] = (char)((new_APIC_frame_content_size) & 0xFF);
        offset += 3;
    }
    else
    {
        taginfo->header_buffer[offset] = (char)((new_APIC_frame_content_size >> 24) & 0xFF);
        taginfo->header_buffer[offset+1] = (char)((new_APIC_frame_content_size >> 16) & 0xFF);
        taginfo->header_buffer[offset+2] = (char)((new_APIC_frame_content_size >> 8) & 0xFF);
        taginfo->header_buffer[offset+3] = (char)((new_APIC_frame_content_size) & 0xFF);
        offset += 4;
    }

    if(taginfo->IDs_content_size[6] == 0 && taginfo->version[2] != 2)
    {
        taginfo->header_buffer[offset+4] = 0;
        taginfo->header_buffer[offset+5] = 0;
        taginfo->header_buffer[offset+6] = 0;
    }

    if(taginfo->version[2] != '2')
    {
        offset += 3;
    
        taginfo->header_buffer[offset] = 'i';
        taginfo->header_buffer[offset+1] = 'm';
        taginfo->header_buffer[offset+2] = 'a';
        taginfo->header_buffer[offset+3] = 'g';
        taginfo->header_buffer[offset+4] = 'e';
        taginfo->header_buffer[offset+5] = '/';

        offset += 6;

        for(int i = 0; i < strlen(extension); i++)
        taginfo->header_buffer[offset+i] = extension[i];

        offset += strlen(extension);

        taginfo->header_buffer[offset] = 0;
        taginfo->header_buffer[offset+1] = 0;
        taginfo->header_buffer[offset+2] = 0;

        offset += 3;
    }
    else
    {
        if(strcmp(extension, "jpeg") == 0 || strcmp(extension, "jpg") == 0)
        {
            taginfo->header_buffer[offset] = 0;
            taginfo->header_buffer[offset+1] = 'J';
            taginfo->header_buffer[offset+2] = 'P';
            taginfo->header_buffer[offset+3] = 'G';
        }
        else if(strcmp(extension, "png"))
        {
            taginfo->header_buffer[offset] = 0;
            taginfo->header_buffer[offset+1] = 'P';
            taginfo->header_buffer[offset+2] = 'N';
            taginfo->header_buffer[offset+3] = 'G';
        }
        else
        {
            printf("Unsupported image extension!\n");
            return;
        }

        offset += 4;

        taginfo->header_buffer[offset] = 0;
        taginfo->header_buffer[offset+1] = 0;

        offset += 2;
    }

    FILE *fm = fopen(argv[4], "r");

    fseek(fm, 0, SEEK_END);

    uint old_mp3_file_size = ftell(fm);

    uint old_header_size_till_end_APIC;
    if(taginfo->IDs_content_size[6] == 0)
        old_header_size_till_end_APIC = 10;
    else
        old_header_size_till_end_APIC = (taginfo->IDs_content[6] - taginfo->header_buffer) + taginfo->IDs_content_size[6];

    fseek(fm, old_header_size_till_end_APIC, SEEK_SET);

    uint remaining_byte_len = old_mp3_file_size - old_header_size_till_end_APIC;
    char *remaining_bytes = malloc(remaining_byte_len);

    fread(remaining_bytes, 1, remaining_byte_len, fm);

    fclose(fm);

    char *image_buffer = malloc(new_image_size);

    rewind(fI);
    fread(image_buffer, 1, new_image_size, fI);

    fclose(fI);

    uint new_header_size = taginfo->header_size - 10 - (taginfo->IDs_content_size[6] + 1) + new_APIC_frame_content_size;
    if(taginfo->IDs_content_size[6] == 0)
        new_header_size += 11;

    taginfo->header_buffer[6] = (char)((new_header_size >> 21) & 0x7F);
    taginfo->header_buffer[7] = (char)((new_header_size >> 14) & 0x7F);
    taginfo->header_buffer[8] = (char)((new_header_size >> 7) & 0x7F);
    taginfo->header_buffer[9] = (char)((new_header_size) & 0x7F);
    
    FILE *fw = fopen(argv[4], "w");

    fwrite(taginfo->header_buffer, 1, offset, fw);

    fwrite(image_buffer, 1, new_image_size, fw);

    fwrite(remaining_bytes, 1, remaining_byte_len, fw);

    fclose(fw);

    free(image_buffer);

    free(remaining_bytes);
    
}

void delete_id(TagInfo *taginfo, char *argv[])
{
    if(taginfo->version[0] == '2')
    {
        int i;
        for(i = 0; i < options_len; i++)
            if(strcmp(argv[2], options[i]) == 0)
                break;

        if(taginfo->IDs_content_size[i] == 0)
        {
            printf("%s frame is not present in this file!\n", IDs[i]);
            return;
        }

        uint header_size_to_copy = (taginfo->IDs_content[i] - taginfo->header_buffer);

        if(taginfo->version[2] == '2')
            header_size_to_copy -= 7;
        else
            header_size_to_copy -= 11;

        if(i == 4)
            header_size_to_copy -= 4;

        uint size_till_end_of_frame = (taginfo->IDs_content[i] - taginfo->header_buffer) + taginfo->IDs_content_size[i];

        uint new_header_size = taginfo->header_size - 10 - (size_till_end_of_frame - header_size_to_copy);

        taginfo->header_buffer[6] = (char)((new_header_size >> 21) & 0x7F);
        taginfo->header_buffer[7] = (char)((new_header_size >> 14) & 0x7F);
        taginfo->header_buffer[8] = (char)((new_header_size >> 7) & 0x7F);
        taginfo->header_buffer[9] = (char)((new_header_size) & 0x7F);

        FILE *fr = fopen(argv[3], "r");

        fseek(fr, 0, SEEK_END);

        uint remaining_bytes_len = ftell(fr) - size_till_end_of_frame;

        fseek(fr, size_till_end_of_frame, SEEK_SET);

        char *remaining_bytes = malloc(remaining_bytes_len);

        fread(remaining_bytes, 1, remaining_bytes_len, fr);

        fclose(fr);

        FILE *fw = fopen(argv[3], "w");

        fwrite(taginfo->header_buffer, 1, header_size_to_copy, fw);

        fwrite(remaining_bytes, 1, remaining_bytes_len, fw);

        fclose(fw);
    }
    else
    {
        if(strcmp(argv[2], "-p") == 0)
        {
            printf("Incompatible, ID3v1 version!\n");
            return;
        }

        int i;
        int offset = 0;
        for(i = 0; i < options_len; i++)
        {
            if(strcmp(argv[2], options[i]) == 0)
            {
                for(int j = 0; j < v1sizes[i]; j++)
                    taginfo->header_buffer[offset+j] = 0;

                break;
            }
            offset += v1sizes[i];
        }

        FILE *fr = fopen(argv[3], "r");

        fseek(fr, 0, SEEK_END);
        uint file_size = ftell(fr);

        char *file_buffer = malloc(file_size);
        rewind(fr);
        fread(file_buffer, 1, file_size-125, fr);
        
        fclose(fr);

        memcpy(&file_buffer[file_size-125], taginfo->header_buffer, 125);
        
        FILE *fw = fopen(argv[3], "w");

        fwrite(file_buffer, 1, file_size, fw);

        fclose(fw);

        free(file_buffer);
    }

}