# MP3 Tag Reader and Editor

A C-based command-line application for reading, editing, and managing metadata embedded in MP3 audio files using ID3 tags.

## Features

- **View Tags** – Display metadata such as song title, artist, album, year, genre, and comments.
- **Edit Tags** – Modify existing metadata fields.
- **Delete Tags** – Remove selected metadata fields from MP3 files.
- **Extract Album Artwork** – Extract embedded album artwork from MP3 files.
- **Replace Album Artwork** – Replace the existing embedded album artwork with a new image.
- **ID3 Version Support** – Supports ID3v1, ID3v2.2, ID3v2.3, and ID3v2.4.

## Technologies Used

- C Programming Language
- File Operations
- Dynamic Memory Allocation
- Binary File Handling
- Structures and Pointers
- String Manipulation

## Usage

### View Tags

```bash
./mp3tag.exe -v <file.mp3>
```

### Edit Tags

```bash
./mp3tag.exe -e <OPTION> "<value>" <file.mp3>
```

### Delete Tags

```bash
./mp3tag.exe -d <OPTION> <file.mp3>
```

### Extract Album Artwork

```bash
./mp3tag.exe -x <file.mp3>
```

### Replace Album Artwork

```bash
./mp3tag.exe -e -p "<image_file>" <file.mp3>
```

## Available Options

| Option | Description |
|---|---|
| `-t` | Song title |
| `-a` | Artist name |
| `-A` | Album name |
| `-y` | Year |
| `-c` | Genre / Content |
| `-C` | Comments |
| `-p` | Attached picture |

Use `-h` or `--help` to display the command-line help.

## Build and Execution

Build the project using the provided Makefile:

```bash
make
```

Run the application:

```bash
./mp3tag -h
```

## Supported ID3 Formats

- ID3v1
- ID3v2.2
- ID3v2.3
- ID3v2.4

## Limitations

## Limitations

- Full text encoding support is limited to `0x00` (ISO-8859-1).
- `0x01` (UTF-16 with BOM) has partial support for display only. Other text encodings are not supported.
