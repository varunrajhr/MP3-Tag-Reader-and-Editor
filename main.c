/*
    Description  :
        MP3 Tag Reader and Editor is a C-based command-line application developed for managing metadata embedded in MP3 audio files. 
        The application can read, edit and delete metadata and can also extract embedded album artwork from an MP3.
        The project supports ID3v1 and ID3v2.2, ID3v2.3 and ID3v2.4 formats.
        It provides operations for commonly used metadata fields such as song title, artist, album, year, genre, comments and attached pictures. 
        The application uses command-line arguments to provide a simple and efficient interface for performing these operations.

    USAGE:
        To view tag:        ./a.out -v <file.mp3>
        To edit tag:        ./a.out -e <OPTION> "<value>" <file.mp3>
        To delete tag:      ./a.out -d <OPTION> <file.mp3>
        To extract image:   ./a.out -x <file.mp3>

    OPTION:
        -t  song title.
        -a  artist name.
        -A  album name.
        -y  year.
        -c  content/genre.
        -C  comments.
        -p  attached Picture.

    ARGUMENTS:
        <file.mp3>  Required .mp3 file.
        "<value>"   New value that is to be modified in edit mode.
*/

#include <stdio.h>
#include "mp3tag.h"
#include <string.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    TagInfo taginfo;

    ModeType mode = check_mode(argc, argv);

    if(mode == none)
        return 1;

    if(mode == help)
    {
        help_view();
        return 0;
    }

    if(validate_input(argc, argv) == failure)
        return 2;
    if(assign_tag_info(&taginfo, argc, argv) == failure)
        return 3;

    if(mode == view)
        view_tag(&taginfo);
    else if(mode == edit)
        edit_tag(&taginfo, argv);
    else if(mode == rep_img)
        replace_image(&taginfo, argv);
    else if(mode == delete)
        delete_id(&taginfo, argv);
    else
        extract_image(&taginfo);

    free(taginfo.header_buffer);
    return 0;
}
