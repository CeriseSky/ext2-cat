#include <stdio.h>
#include <stdlib.h>
#include "ext2.h"
#include "inode.h"
#include <memory.h>

/* format: command image_path */
#define FORMAT_ARGC 2
#define FORMAT_EXAMPLE "ext2-ls <disk image>"
#define FORMAT_ARG_PATH 1

main(argc, argv)
  char **argv;
{
  if(argc != FORMAT_ARGC) {
    /* -1 from argc because the first arg is the program name */
    fprintf(stderr, "Expected %i args: %s\n", FORMAT_ARGC - 1, FORMAT_EXAMPLE);
    return EXIT_FAILURE;
  }

  ext2_Disk disk;
  if(ext2_Disk_openImage(&disk, argv[FORMAT_ARG_PATH]) != EXT2_SUCCESS) {
    fprintf(stderr, "Failed to open file system on disk image \"%s\"\n",
            argv[FORMAT_ARG_PATH]);
    return EXIT_FAILURE;
  }

  ext2_Inode rootDirInode;
  if(ext2_Inode_getInfo(&rootDirInode, &disk, EXT2_ROOT_DIR_INODE) !=
    EXT2_SUCCESS) {
    fprintf(stderr, "Failed to open the root directory\n");
    return EXIT_FAILURE;
  }

  uint8_t *rootDirData = malloc(rootDirInode.sizeLow);
  if(ext2_Inode_readData(&rootDirInode, &disk, 0, rootDirInode.sizeLow,
                         rootDirData)) {
    fprintf(stderr, "Failed to read the root directory\n");
    return EXIT_FAILURE;
  }

  int i;
  uint32_t currentOffset = 0;
  uint32_t targetInode = 0;
  for(i = 0; currentOffset < rootDirInode.sizeLow; i++) {
    uint32_t inode = *(uint32_t *)(rootDirData + currentOffset + 0);
    uint16_t size = *(uint16_t *)(rootDirData + currentOffset + 4);
    uint8_t nameLength = *(uint8_t *)(rootDirData + currentOffset + 6);
    char *name = rootDirData + currentOffset + 8;
    if(nameLength == 8 && !memcmp(name, "test.txt", 8)) {
      targetInode = inode;
      break;
    }
    currentOffset += size;
  }

  if(!targetInode) {
    fprintf(stderr, "Failed to find test.txt\n");
    return EXIT_FAILURE;
  }

  ext2_Inode testInode;
  ext2_Inode_getInfo(&testInode, &disk, targetInode);
  char *testBuffer = malloc(testInode.sizeLow);
  ext2_Inode_readData(&testInode, &disk, 0, testInode.sizeLow, testBuffer);
  printf("%s\n", testBuffer);

  ext2_Disk_close(&disk);
  return EXIT_SUCCESS;
}

