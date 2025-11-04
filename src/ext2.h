#ifndef _EXT2_H_
#define _EXT2_H_

#include <stdio.h>
#include "superblock.h"
#include <stdint.h>
#include "blockGroupDescriptor.h"

typedef struct {
  FILE *image;
  ext2_Maj1Superblock superblock;
  uint32_t blockSize;

  ext2_blockGroupDescriptor *blockGroupDescriptorTable;
  uint32_t numBlockGroups;
} ext2_Disk;

typedef enum {
  EXT2_SUCCESS,
  EXT2_NO_IMAGE,
  EXT2_SUPERBLOCK_SEEK_FAILURE,
  EXT2_SUPERBLOCK_READ_FAILURE,
  EXT2_NO_SUPERBLOCK,
  EXT2_INVALID_SUPERBLOCK,
  EXT2_BLOCK_SEEK_FAILURE,
  EXT2_BLOCK_READ_FAILURE,
  EXT2_NO_BLOCK_GROUP_DESCRIPTOR_TABLE,
  EXT2_INODE_READ_FAILURE,
  EXT2_INVALID_INODE,
  EXT2_BUFFER_MALLOC_FAILURE,
  EXT2_BUFFER_READ_FAILURE,
  EXT2_OUT_OF_RANGE,      /* debug error that should be removed as soon as
                             it stops being used in Inode_readData */
} ext2_STATUS;

/* Attempts to open a file system that already exists on image */
ext2_STATUS ext2_Disk_openImage(/* diskOut, path */)/*
  ext2_Disk *diskOut; // pointer to uninitialised disk
  const char *path;   // file path of the disk image
*/;

/* Cleans up the data in ext2_Disk */
void ext2_Disk_close(/* disk */)/*
  ext2_Disk *disk;    // pointer to initialised disk
*/;

/* Attempts to read the superblock on an initialialised ext2_Disk */
ext2_STATUS ext2_Disk_readSuperblock(/* disk */)/*
  ext2_Disk *disk;
*/;

/* Attempts to read a given block from an initialised ext2_Disk */
ext2_STATUS ext2_Disk_readBlock(/* disk, block, dataOut */)/*
  ext2_Disk *disk;
  uint32_t block;
  void *dataOut; // pointer to (already allocated) buffer
*/;

/* Attempts to read multiple contiguous blocks from an initialised ext2_Disk. */
ext2_STATUS ext2_Disk_readBlocks(/* disk, start, count, dataOut */)/*
  ext2_Disk *disk;
  uint32_t start;
  uint32_t count; // number of blocks to read
  void *dataOut;
*/;

/* Attempts to read an inode from an initialised ext2_Disk */
ext2_STATUS ext2_Inode_getInfo(/* inodeOut, disk, inodeNumber */)/*
  ext2_Inode *inodeOut;
  ext2_Disk *disk;
  uint32_t inodeNumber;
*/;

/* Attempts to read a number of bytes from an inode */
ext2_STATUS ext2_Inode_readData(/* inode, disk, offset, size, dataOut */)/*
  ext2_Inode *inode;
  ext2_Disk *disk;
  uint32_t offset;
  uint32_t size;
  void * dataOut;
*/;

#endif

