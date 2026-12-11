#include "mp3tag.h"

char *IDs[] = {"TIT2", "TPE1", "TALB", "TYER", "COMM", "TCON", "APIC"};
char *IDs2[] = {"TT2", "TP1", "TAL", "TYE", "COM", "TCO", "PIC"};
char *options[] = {"-t", "-a", "-A", "-y", "-C", "-c"};
char v1sizes[] = {30, 30, 30, 4, 30, 1};

ModeType check_mode(int argc, char *argv[])
{
    // Check number of arguments
    if(argc < 2)
    {
        printf("Enter Arguments!\nUse argument -h or --help\n");
        return none;
    }
    if(argc > 5)
    {
        printf("Too many arguments!\nUse argument -h or --help\n");
        return none;
    }
    
    // Check argument type
    if((argc == 2) && (strcmp(argv[1],"-h") == 0 || strcmp(argv[1], "--help") == 0))
        return help;
    if(argc == 3)
    {
        if(strcmp(argv[1], "-v") == 0)
            return view;
        if(strcmp(argv[1], "-x") == 0)
            return extract;
    }
    if(argc == 4)
    {
        if(strcmp(argv[1], "-d") == 0) 
            return delete;
    }
    if(argc == 5)
    {
        if(strcmp(argv[1], "-e") == 0)
        {
            if(strcmp(argv[2], "-p") == 0)
                return rep_img;
            for(int i = 0; i < options_len; i++)
            {
                if(strncmp(argv[2], options[i], 2) == 0)
                    return edit;
            }
            printf("Invalid options argument!\nUse argument -h or --help\n");
            return none;
        }
    }

    printf("Wrong arguments!\nUse argument -h or --help\n");
    return none; 
}

void help_view()
{
    printf("USAGE:\n");
    printf("    To view tag:        ./mp3tag.exe -v <file.mp3>\n");
    printf("    To edit tag:        ./mp3tag.exe -e <OPTION> \"<value>\" <file.mp3>\n");
    printf("    To delete tag:      ./mp3tag.exe -d <OPTION> <file.mp3>\n");
    printf("    To extract image:   ./mp3tag.exe -x <file.mp3>\n");
    printf("OPTION:\n");
    printf("    -t  song title.\n");
    printf("    -a  artist name.\n");
    printf("    -A  album name.\n");
    printf("    -y  year.\n");
    printf("    -c  content/genre.\n");
    printf("    -C  comments.\n");
    printf("    -p  attached Picture.\n");
    printf("ARGUMENTS:\n");
    printf("    <file.mp3>  Required .mp3 file.\n");
    printf("    \"<value>\"   New value that is to be modified in edit mode.\n");
}

Status validate_input(int argc, char *argv[])
{
    // Check file extension
    char *temp = argv[argc-1];
    while(*temp)
        temp++;
    while(*temp != '.' && temp != argv[argc-1])
        temp--;
    if(temp == argv[argc-1])
    {
        printf("No file extension!\n");
        return failure;
    }
    if(strcmp(temp, ".mp3"))
    {
        printf("Invalid file extension!\n");
        return failure;
    }

    FILE *fp = fopen(argv[argc-1], "r");

    // Check file exists
    if(fp == NULL)
    {
        perror("Cannot open file!\n ");
        return failure;
    }

    fclose(fp);

    return success;
}

Status assign_tag_info(TagInfo *taginfo, int argc, char *argv[])
{
    // Assign file name
    taginfo->fname = argv[argc-1];

    FILE *fp = fopen(argv[argc-1], "r");

    // Find and assign version to structure
    if(find_assign_version(taginfo, argv[argc-1]) == failure)
        return failure;

    if(*taginfo->version == '2')
    {
        unsigned char temp_size[4];

        fseek(fp, 6, SEEK_SET);
        fread(temp_size, 1, 4, fp);

        taginfo->header_size = calculate_syncsafe_int(temp_size); // Calculate the total header size

        taginfo->header_size += 10; // Add the initial 10 bytes

        taginfo->header_buffer = malloc(taginfo->header_size); // Create header buffer
        rewind(fp);
        fread(taginfo->header_buffer, 1, taginfo->header_size, fp); // Read Full header to buffer

        // Extended Header Check (i.e present in version 2.3 and 2.4 and is optional i.e may or may not be present)
        unsigned char flags;
        fseek(fp, 5, SEEK_SET);
        fread(&flags, 1, 1, fp);

        if(flags & (1<<6))
        {
            printf("Extended header is present!\n");
            return failure;
        }
        
        // Initialize the ID_content and ID_content_size arrays to null and 0
        initialize_ID_content_arr(taginfo);

        int offset = 10;
        while(offset < taginfo->header_size)
        {
            char temp_ID[4];
            strncpy(temp_ID, &taginfo->header_buffer[offset], 4);
            if(temp_ID[0] == 0 && temp_ID[1] == 0 && temp_ID[2] == 0 && temp_ID[3] == 0)
                break;
            
            uint size = 0;  
            if(taginfo->version[2] == '2')
            {
                offset += 3;
                size = calculate_3byte_int(&taginfo->header_buffer[offset]);
                offset += 3;
            }
            else if(taginfo->version[2] == '3')
            {
                offset += 4;
                size = calculate_int(&taginfo->header_buffer[offset]);
                offset += 6;
            }
            else
            {
                offset += 4;
                size = calculate_syncsafe_int(&taginfo->header_buffer[offset]);
                offset += 6;
            }
        
            for(int i = 0; i < IDs_len; i++)
            {
                if(taginfo->version[2] == '2')
                {
                    if(strncmp(IDs2[i], temp_ID, 3) == 0)
                    {
                        taginfo->IDs_content_size[i] = size-1;
                        taginfo->IDs_content[i] = &taginfo->header_buffer[offset+1]; 
                        break;
                    }
                }
                else
                {
                    if(strncmp(IDs[i], temp_ID, 4) == 0)
                    {
                        taginfo->IDs_content_size[i] = size-1;
                        taginfo->IDs_content[i] = &taginfo->header_buffer[offset+1]; 
                        break;
                    }
                }
            }
            offset += size;
        }

        taginfo->COMMcont = taginfo->IDs_content[4];
        do{
            taginfo->IDs_content_size[4]--;
        }
        while(*taginfo->IDs_content[4]++ != 0);      
        // increment over null termination of description i.e COMM header id - 3bytes language - description with null termination - comments
    }
    else if(*taginfo->version == '1')
    {
        taginfo->header_buffer = malloc(125);
        fseek(fp, -125, SEEK_END);
        fread(taginfo->header_buffer, 1, 125, fp);
        int offset = 0;
        for(int i = 0; i < 6; i++)
        {
            taginfo->IDs_content[i] = &taginfo->header_buffer[offset];
            taginfo->IDs_content_size[i] = v1sizes[i];

            offset += v1sizes[i];
        }
    }

    fclose(fp);
    
    return success;
}

Status find_assign_version(TagInfo *taginfo, char *fname)
{
    FILE *fp = fopen(fname, "r");

    // Check and assign ID3 tag
    unsigned char signature[3];
    fread(signature, 1, 3, fp);
    if(signature[0] != 'I' || signature[1] != 'D' || signature[2] != '3')
    {
        // ID3V2 tag not found, check for ID3V1 tag
        fseek(fp, -128, SEEK_END);
        fread(signature, 1, 3, fp);
        if(signature[0] != 'T' || signature[1] != 'A' || signature[2] != 'G')
        {
            printf("No ID3 Tags found!\n");
            fclose(fp);
            return failure;
        }
        else
            strcpy(taginfo->version, "1.0");
    }
    else
    {
        fseek(fp, 3, SEEK_SET);
        char version;
        fread(&version, 1, 1, fp);
        if(version == 2)
            strcpy(taginfo->version, "2.2");
        else if(version == 3)
            strcpy(taginfo->version, "2.3");
        else if(version == 4)
            strcpy(taginfo->version, "2.4");
        else
        {
            printf("Unknow ID3 version!\n");
            return failure;
        }
    }

    fclose(fp);
}

void initialize_ID_content_arr(TagInfo *taginfo)
{
    for(int i = 0; i < IDs_len; i++)
    {
        taginfo->IDs_content_size[i] = 0;
        taginfo->IDs_content[i] = "\0";
    }
}

uint calculate_syncsafe_int(char *byte_arr)
{
    uint num = 0;
    num = (((uint)byte_arr[0] & 0x7F) << 21) 
            | (((uint)byte_arr[1] & 0x7F) << 14) 
            | (((uint)byte_arr[2] & 0x7F) << 7) 
            | ((uint)byte_arr[3] & 0x7F);

    return num;
}

uint calculate_3byte_int(char *byte_arr)
{
    uint num = 0;
    num = (((uint)byte_arr[0] & 0xFF) << 16) 
            | (((uint)byte_arr[1] & 0xFF) << 8) 
            | ((uint)byte_arr[2] & 0xFF);

    return num;
}

uint calculate_int(char *byte_arr)
{
    uint num = 0;
    num = (((uint)byte_arr[0] & 0xFF) << 24) 
            | (((uint)byte_arr[1] & 0xFF) << 16) 
            | (((uint)byte_arr[2] & 0xFF) << 8) 
            | ((uint)byte_arr[3] & 0xFF);
    
    return num;
}

void view_tag(TagInfo *taginfo)
{
    int flag = 0;
    for(int i = 0; i < 5; i++)
    {
        if((char)*taginfo->IDs_content[i] == (char)0xFF || (char)*taginfo->IDs_content[i] == (char)0xFE)
        {
            flag = 1;
            convert_utf16(taginfo->IDs_content[i], taginfo->IDs_content_size[i]);
            printf("%d converted\n", i);
        }
        printf("%hhx \n", *taginfo->IDs_content[i]);
    }
    if(flag)
        printf("!Tag content contains UTF-16 encoding!\n!Content may not be correct!\n\n");

    printf("===========================================================================\n");
    printf("ID3v%s:\n", taginfo->version);
    printf("===========================================================================\n");
    printf("Song Title: %.*s\n", taginfo->IDs_content_size[0], taginfo->IDs_content[0]);
    printf("Artsit Name: %.*s\n", taginfo->IDs_content_size[1], taginfo->IDs_content[1]);
    printf("Album: %.*s\n", taginfo->IDs_content_size[2], taginfo->IDs_content[2]);
    printf("Year: %.*s\n", taginfo->IDs_content_size[3], taginfo->IDs_content[3]);
    if(taginfo->version[0] == '1')
        printf("Genre: %d\n", *taginfo->IDs_content[5]);
    else
        printf("Content: %.*s\n", taginfo->IDs_content_size[5], taginfo->IDs_content[5]);
    printf("Comments: %.*s\n", taginfo->IDs_content_size[4], taginfo->IDs_content[4]);
    printf("===========================================================================\n");
}

void extract_image(TagInfo *taginfo)
{
    if(taginfo->IDs_content_size[6] == 0)
    {
        printf("APIC frame is not present!\n");
        return;
    }

    if(taginfo->version[0] == '1')
    {
        printf("ID3v1 cannot have pictures!\n");
        return;
    }
    char *extension = taginfo->IDs_content[6];
    char *image_data = taginfo->IDs_content[6];

    if(taginfo->version[2] != '2')
    {
        while(*extension++ != '/');
        while(*image_data++);
    }
    else
        image_data += 3;
    
    image_data++;
    while(*image_data++);

    uint image_size = taginfo->IDs_content_size[6] - (image_data - taginfo->IDs_content[6]);

    char fname[25] = "Extracted_image";
    strcat(fname, ".");
    if(taginfo->version[2] == '2')
        strncat(fname, extension, 3);
    else
        strcat(fname, extension);

    FILE *fI = fopen(fname, "w");
    fwrite(image_data, 1, image_size, fI);
    fclose(fI);
}

// Delete if theres issue
void convert_utf16(char *ptr, int size)
{
    char *temp = ptr;
    if((char)*ptr == (char)0xFF)
        temp = ptr + 2;
    else
        temp = ptr + 3;
    
    int i;
    for(i = 0; i < size/2; i++)
    {
        ptr[i] = (char)*temp;
        temp += 2;
    }
    ptr[i] = '\0';
}