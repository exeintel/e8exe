/*
 * e8exe - File Metadata Editor
 * Developer: ExEintel
 * Description: Utility for modifying file metadata
 */

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <shobjidl.h>
#include <propkey.h>
#include <propsys.h>

#define VERSION "1.0.0"
#define MAX_PATH_LEN 512
#define MAX_STR 256

typedef struct {
    char filepath[MAX_PATH_LEN];
    char filename[MAX_STR];
    char extension[MAX_STR];
    char created[MAX_STR];
    char modified[MAX_STR];
    char accessed[MAX_STR];
    int readonly;
    int hidden;
    int archive;
    int indexed;
    int compressed;
    char company[MAX_STR];
} FileSystemAttrs;

typedef struct {
    char title[MAX_STR];
    char author[MAX_STR];
    char tags[MAX_STR];
    char comment[MAX_STR];
    int rating;
} ImageMetadata;

typedef struct {
    char title[MAX_STR];
    char artist[MAX_STR];
    char album[MAX_STR];
    char genre[MAX_STR];
    int track_number;
} AudioMetadata;

typedef struct {
    char title[MAX_STR];
    char director[MAX_STR];
    int year;
    int rating;
} VideoMetadata;

typedef struct {
    char title[MAX_STR];
    char subject[MAX_STR];
    char keywords[MAX_STR];
    char comments[MAX_STR];
    char company[MAX_STR];
} DocumentMetadata;

typedef struct {
    char description[MAX_STR];
    char tags[MAX_STR];
} AnyFileMetadata;

void print_help() {
    printf("e8exe - File Metadata Editor v%s\n", VERSION);
    printf("Developer: ExEintel\n\n");
    printf("Usage: e8exe [options] <config_file>\n\n");
    printf("Options:\n");
    printf("  -h, --help     Show this help message\n");
    printf("  -v, --version  Show version information\n");
    printf("  -f <file>      Specify target file\n");
    printf("  -c <config>    Specify config file (default: config.ini)\n");
    printf("\nExamples:\n");
    printf("  e8exe -f image.jpg\n");
    printf("  e8exe -c myconfig.ini -f document.pdf\n");
}

void print_version() {
    printf("e8exe version %s\n", VERSION);
    printf("Developer: ExEintel\n");
    printf("Platform: Windows\n");
}

int parse_config(const char* config_path, FileSystemAttrs* fs_attrs,
                 ImageMetadata* img_meta, AudioMetadata* audio_meta,
                 VideoMetadata* vid_meta, DocumentMetadata* doc_meta,
                 AnyFileMetadata* any_meta) {
    FILE* fp = fopen(config_path, "r");
    if (!fp) {
        printf("Error: Cannot open config file: %s\n", config_path);
        return 0;
    }

    char line[512];
    char section[64] = {0};

    while (fgets(line, sizeof(line), fp)) {
        char trimmed[512];
        strncpy(trimmed, line, sizeof(trimmed) - 1);
        trimmed[sizeof(trimmed) - 1] = '\0';

        int len = strlen(trimmed);
        while (len > 0 && (trimmed[len-1] == '\n' || trimmed[len-1] == '\r' || trimmed[len-1] == ' ' || trimmed[len-1] == '\t')) {
            trimmed[len-1] = '\0';
            len--;
        }

        while (len > 0 && (trimmed[0] == ' ' || trimmed[0] == '\t')) {
            memmove(trimmed, trimmed + 1, len);
            len--;
            trimmed[len] = '\0';
        }

        if (trimmed[0] == ';' || trimmed[0] == '#' || len == 0) continue;

        if (trimmed[0] == '[') {
            char* end = strchr(trimmed, ']');
            if (end) {
                strncpy(section, trimmed + 1, end - trimmed - 1);
                section[end - trimmed - 1] = '\0';
            }
            continue;
        }

        char* eq = strchr(trimmed, '=');
        if (!eq) continue;

        *eq = '\0';
        char* key = trimmed;
        char* value = eq + 1;

        while (strlen(key) > 0 && (key[strlen(key)-1] == ' ' || key[strlen(key)-1] == '\t')) key[strlen(key)-1] = '\0';
        while (strlen(value) > 0 && (value[0] == ' ' || value[0] == '\t')) value++;

        if (strcmp(section, "FileSystem") == 0) {
            if (strcmp(key, "filepath") == 0) strncpy(fs_attrs->filepath, value, MAX_PATH_LEN-1);
            else if (strcmp(key, "filename") == 0) strncpy(fs_attrs->filename, value, MAX_STR-1);
            else if (strcmp(key, "extension") == 0) strncpy(fs_attrs->extension, value, MAX_STR-1);
            else if (strcmp(key, "created") == 0) strncpy(fs_attrs->created, value, MAX_STR-1);
            else if (strcmp(key, "modified") == 0) strncpy(fs_attrs->modified, value, MAX_STR-1);
            else if (strcmp(key, "accessed") == 0) strncpy(fs_attrs->accessed, value, MAX_STR-1);
            else if (strcmp(key, "readonly") == 0) fs_attrs->readonly = atoi(value);
            else if (strcmp(key, "hidden") == 0) fs_attrs->hidden = atoi(value);
            else if (strcmp(key, "archive") == 0) fs_attrs->archive = atoi(value);
            else if (strcmp(key, "indexed") == 0) fs_attrs->indexed = atoi(value);
            else if (strcmp(key, "compressed") == 0) fs_attrs->compressed = atoi(value);
            else if (strcmp(key, "company") == 0) strncpy(fs_attrs->company, value, MAX_STR-1);
        }
        else if (strcmp(section, "Image") == 0) {
            if (strcmp(key, "title") == 0) strncpy(img_meta->title, value, MAX_STR-1);
            else if (strcmp(key, "author") == 0) strncpy(img_meta->author, value, MAX_STR-1);
            else if (strcmp(key, "tags") == 0) strncpy(img_meta->tags, value, MAX_STR-1);
            else if (strcmp(key, "comment") == 0) strncpy(img_meta->comment, value, MAX_STR-1);
            else if (strcmp(key, "rating") == 0) img_meta->rating = atoi(value);
        }
        else if (strcmp(section, "Audio") == 0) {
            if (strcmp(key, "title") == 0) strncpy(audio_meta->title, value, MAX_STR-1);
            else if (strcmp(key, "artist") == 0) strncpy(audio_meta->artist, value, MAX_STR-1);
            else if (strcmp(key, "album") == 0) strncpy(audio_meta->album, value, MAX_STR-1);
            else if (strcmp(key, "genre") == 0) strncpy(audio_meta->genre, value, MAX_STR-1);
            else if (strcmp(key, "track_number") == 0) audio_meta->track_number = atoi(value);
        }
        else if (strcmp(section, "Video") == 0) {
            if (strcmp(key, "title") == 0) strncpy(vid_meta->title, value, MAX_STR-1);
            else if (strcmp(key, "director") == 0) strncpy(vid_meta->director, value, MAX_STR-1);
            else if (strcmp(key, "year") == 0) vid_meta->year = atoi(value);
            else if (strcmp(key, "rating") == 0) vid_meta->rating = atoi(value);
        }
        else if (strcmp(section, "Document") == 0) {
            if (strcmp(key, "title") == 0) strncpy(doc_meta->title, value, MAX_STR-1);
            else if (strcmp(key, "subject") == 0) strncpy(doc_meta->subject, value, MAX_STR-1);
            else if (strcmp(key, "keywords") == 0) strncpy(doc_meta->keywords, value, MAX_STR-1);
            else if (strcmp(key, "comments") == 0) strncpy(doc_meta->comments, value, MAX_STR-1);
            else if (strcmp(key, "company") == 0) strncpy(doc_meta->company, value, MAX_STR-1);
        }
        else if (strcmp(section, "AnyFile") == 0) {
            if (strcmp(key, "description") == 0) strncpy(any_meta->description, value, MAX_STR-1);
            else if (strcmp(key, "tags") == 0) strncpy(any_meta->tags, value, MAX_STR-1);
        }
    }

    fclose(fp);
    return 1;
}

int set_file_attributes_cmd(const char* filepath, FileSystemAttrs* attrs) {
    DWORD flags = GetFileAttributes(filepath);
    if (flags == INVALID_FILE_ATTRIBUTES) {
        printf("Error: Cannot get attributes for %s\n", filepath);
        return 0;
    }

    if (attrs->readonly != -1) {
        if (attrs->readonly) flags |= FILE_ATTRIBUTE_READONLY;
        else flags &= ~FILE_ATTRIBUTE_READONLY;
    }
    if (attrs->hidden != -1) {
        if (attrs->hidden) flags |= FILE_ATTRIBUTE_HIDDEN;
        else flags &= ~FILE_ATTRIBUTE_HIDDEN;
    }
    if (attrs->archive != -1) {
        if (attrs->archive) flags |= FILE_ATTRIBUTE_ARCHIVE;
        else flags &= ~FILE_ATTRIBUTE_ARCHIVE;
    }

    if (!SetFileAttributes(filepath, flags)) {
        printf("Error: Cannot set file attributes\n");
        return 0;
    }

    if (strlen(attrs->filename) > 0) {
        char new_path[MAX_PATH_LEN];
        char drive[MAX_STR], dir[MAX_STR], ext[MAX_STR];
        _splitpath(filepath, drive, dir, NULL, ext);
        _makepath(new_path, drive, dir, attrs->filename, ext);
        if (!MoveFile(filepath, new_path)) {
            printf("Error: Cannot rename file\n");
        } else {
            printf("File renamed to: %s\n", new_path);
        }
    }

    return 1;
}

int main(int argc, char* argv[]) {
    FileSystemAttrs fs_attrs = {0};
    ImageMetadata img_meta = {0};
    AudioMetadata audio_meta = {0};
    VideoMetadata vid_meta = {0};
    DocumentMetadata doc_meta = {0};
    AnyFileMetadata any_meta = {0};

    fs_attrs.readonly = -1;
    fs_attrs.hidden = -1;
    fs_attrs.archive = -1;
    fs_attrs.indexed = -1;
    fs_attrs.compressed = -1;

    char config_file[MAX_PATH_LEN] = "config.ini";
    char target_file[MAX_PATH_LEN] = {0};

    if (argc < 2) {
        print_help();
        return 0;
    }

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_help();
            return 0;
        } else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--version") == 0) {
            print_version();
            return 0;
        } else if (strcmp(argv[i], "-f") == 0 && i + 1 < argc) {
            strncpy(target_file, argv[++i], MAX_PATH_LEN - 1);
        } else if (strcmp(argv[i], "-c") == 0 && i + 1 < argc) {
            strncpy(config_file, argv[++i], MAX_PATH_LEN - 1);
        } else if (argv[i][0] != '-') {
            strncpy(config_file, argv[i], MAX_PATH_LEN - 1);
        }
    }

    if (strlen(target_file) == 0) {
        printf("Error: No target file specified. Use -f <file>\n");
        return 1;
    }

    if (!parse_config(config_file, &fs_attrs, &img_meta, &audio_meta, &vid_meta, &doc_meta, &any_meta)) {
        return 1;
    }

    if (strlen(fs_attrs.filepath) == 0) {
        strncpy(fs_attrs.filepath, target_file, MAX_PATH_LEN - 1);
    }

    printf("e8exe - Processing file: %s\n", fs_attrs.filepath);
    printf("Developer: ExEintel\n\n");

    set_file_attributes_cmd(fs_attrs.filepath, &fs_attrs);

    printf("Done.\n");
    return 0;
}
