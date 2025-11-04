#include "ext2.h"
#include <stdlib.h>
#include "inode.h"
#include <memory.h>
#include <sys/param.h>

/* Attempts to open a file system that already exists on image */
ext2_STATUS ext2_Disk_openImage(diskOut, path)
  ext2_Disk *diskOut;
  const char *path;
{
  uint32_t blockSize;

  if(!(diskOut->image = fopen(path, "r")))
     return EXT2_NO_IMAGE;

  if(ext2_Disk_readSuperblock(diskOut) != EXT2_SUCCESS)
    return EXT2_NO_SUPERBLOCK;

  if(diskOut->superblock.base.signature != EXT2_SIGNATURE)
    return EXT2_INVALID_SUPERBLOCK;

  blockSize = 1024 << diskOut->superblock.base.blockSizePower;
  diskOut->blockSize = blockSize;

  #ifdef VERBOSE
  /* This took. FOREVER. */
  printf("Information for \"%s\":\n"
         "Total inodes: %u\n"
         "Total blocks: %u\n"
         "Reserved blocks: %u\n"
         "Unallocated blocks: %u\n"
         "Unallocated inodes: %u\n"
         "Starting block number: %u\n"
         "Block size: %u\n"
         "Fragment size: %u\n"
         "Blocks per group: %u\n"
         "Fragments per block group: %u\n"
         "Inodes per block group: %u\n"
         "Last mount time: %u\n"
         "Last write time: %u\n"
         "Times mounted since last check: %u\n"
         "Maximum mounts before a mandatory check: %u\n"
         "Ext2 signature: 0x%x\n"
         "File system state: %s\n",
         path, diskOut->superblock.base.totalInodes,
         diskOut->superblock.base.totalBlocks,
         diskOut->superblock.base.numReservedBlocks,
         diskOut->superblock.base.numUnallocatedBlocks,
         diskOut->superblock.base.numUnallocatedInodes,
         diskOut->superblock.base.startingBlock,
         1024 << diskOut->superblock.base.blockSizePower,
         1024 << diskOut->superblock.base.fragmentSizePower,
         diskOut->superblock.base.blocksPerGroup,
         diskOut->superblock.base.fragmentsPerBlockGroup,
         diskOut->superblock.base.inodesPerBlockGroup,
         diskOut->superblock.base.lastMountTimePOSIX,
         diskOut->superblock.base.lastWriteTimePOSIX,
         diskOut->superblock.base.numUncheckedMounts,
         diskOut->superblock.base.maxUncheckedMounts,
         diskOut->superblock.base.signature,
         diskOut->superblock.base.state == EXT2_STATE_CLEAN ? "Healthy" :
                                                              "Unhealthy");
  if(diskOut->superblock.base.errorHandlingMethod == EXT2_IGNORE_ERRORS)
    printf("Error handling method: ignore\n");
  else if(diskOut->superblock.base.errorHandlingMethod == EXT2_REMOUNT_RO)
    printf("Error handling method: remount as read-only\n");
  else if(diskOut->superblock.base.errorHandlingMethod == EXT2_PANIC)
    printf("Error handling method: Kernel panic\n");
  else
    printf("Error handling method: unknown\n");
  printf("Version: %u.%u\n"
         "Time of last check: %u\n"
         "Seconds between mandatory checks: %u\n"
         "Vendor ID: %u\n"
         "User ID with reserved block access: %u\n"
         "Group ID with reserved block access: %u\n"
         "First non-reserved inode: %u\n"
         "Inode size: %u bytes\n"
         "Block group containing this superblock: %u\n"
         "Optional features: 0x%x\n"
         "Required features: 0x%x\n"
         "Required features for write operations: 0x%x\n"
         "First byte of UUID: 0x%x\n"
         "Volume name: %.16s\n"
         "Last mountpoint: %s\n",
         diskOut->superblock.base.versionMajor,
         diskOut->superblock.base.versionMinor,
         diskOut->superblock.base.lastCheckTimePOSIX,
         diskOut->superblock.base.checkIntervalPOSIX,
         diskOut->superblock.base.vendorID,
         diskOut->superblock.base.reservedUser,
         diskOut->superblock.base.reservedGroup,
         diskOut->superblock.extension.numReservedInodes,
         diskOut->superblock.extension.sizeofInode,
         diskOut->superblock.extension.currentBlockGroup,
         diskOut->superblock.extension.optionalFeatures,
         diskOut->superblock.extension.requiredFeatures,
         diskOut->superblock.extension.writeRequiredFeatures,
         diskOut->superblock.extension.UUID[0],
         diskOut->superblock.extension.volumeName,
         diskOut->superblock.extension.lastMountPath);
  #endif

  /* Super gurthy line here. The modulo bit is just to round up the division
     which itself should be fairly self explanatory */
  diskOut->numBlockGroups = (diskOut->superblock.base.totalInodes %
                            diskOut->superblock.base.inodesPerBlockGroup ?
                            1 : 0) + (diskOut->superblock.base.totalInodes /
                            diskOut->superblock.base.inodesPerBlockGroup);
  #ifdef VERBOSE
  printf("Total block groups: %u\n", diskOut->numBlockGroups);
  #endif

  /* rounds up to give the block number immediately after the superblock */
  uint32_t blockGroupDescriptorLocation = (SUPERBLOCK_END % blockSize ? 1 : 0)
                                          + SUPERBLOCK_END / blockSize;
  #ifdef VERBOSE
  printf("Block group descriptor location: block %u\n",
         blockGroupDescriptorLocation);
  #endif

  uint32_t bgdtSize = sizeof(ext2_blockGroupDescriptor) *
                      diskOut->numBlockGroups;
  uint32_t bgdtBlocks = (bgdtSize % blockSize ? 1 : 0) +
                        bgdtSize / blockSize;
  bgdtSize = bgdtBlocks * blockSize; /* buffer needs to be big enough to store
                                        the data from all blocks */
  if(!(diskOut->blockGroupDescriptorTable = malloc(bgdtSize)))
    return EXT2_NO_BLOCK_GROUP_DESCRIPTOR_TABLE;
  if(ext2_Disk_readBlocks(diskOut, blockGroupDescriptorLocation,
                          bgdtBlocks, diskOut->blockGroupDescriptorTable) !=
     EXT2_SUCCESS)
    return EXT2_NO_BLOCK_GROUP_DESCRIPTOR_TABLE;

  #ifdef VERBOSE
  int i;
  for(i = 0; i < diskOut->numBlockGroups; i++) {
    printf("Found block group %i:\n"
           "  Block usage bitmap location: block %u\n"
           "  Inode usage bitmap location: block %u\n"
           "  Inode table location: block %u\n"
           "  Total unallocated blocks: %u\n"
           "  Total unallocated inodes: %u\n"
           "  Total directories: %u\n",
           i, diskOut->blockGroupDescriptorTable[i].blockUsageBitmapLocation,
           diskOut->blockGroupDescriptorTable[i].inodeUsageBitmapLocation,
           diskOut->blockGroupDescriptorTable[i].inodeTableLocation,
           diskOut->blockGroupDescriptorTable[i].numUnallocatedBlocks,
           diskOut->blockGroupDescriptorTable[i].numUnallocatedInodes,
           diskOut->blockGroupDescriptorTable[i].numDirectories);
  }
  #endif

  return EXT2_SUCCESS;
}

void ext2_Disk_close(disk)
  ext2_Disk *disk;
{
  if(disk->blockGroupDescriptorTable) free(disk->blockGroupDescriptorTable);

  /* the return value can be ignored because even if fclose fails, the stream
     will be inaccessible */
  if(disk->image) (void)fclose(disk->image);
}

ext2_STATUS ext2_Disk_readSuperblock(disk)
  ext2_Disk *disk;
{
  if(fseek(disk->image, SUPERBLOCK_OFFSET, SEEK_SET) < 0)
    return EXT2_SUPERBLOCK_SEEK_FAILURE;

  return fread(&disk->superblock, 1, sizeof(disk->superblock), disk->image) <
         sizeof(disk->superblock) ? EXT2_SUPERBLOCK_READ_FAILURE : EXT2_SUCCESS;
}

ext2_STATUS ext2_Disk_readBlock(disk, block, dataOut)
  ext2_Disk *disk;
  uint32_t block;
  void *dataOut;
{
  uint32_t blockSize = 1024 << disk->superblock.base.blockSizePower;
  long byteOffset = block * blockSize;
  if(fseek(disk->image, byteOffset, SEEK_SET) < 0)
    return EXT2_BLOCK_SEEK_FAILURE;

  return fread(dataOut, 1, blockSize, disk->image) < blockSize ?
    EXT2_BLOCK_READ_FAILURE : EXT2_SUCCESS;
}

ext2_STATUS ext2_Disk_readBlocks(disk, start, count, dataOut)
  ext2_Disk *disk;
  uint32_t start;
  uint32_t count;
  void *dataOut;
{
  uint32_t block, blockSize = 1024 << disk->superblock.base.blockSizePower;
  for(block = start; block < start + count; block++) {
    if(ext2_Disk_readBlock(disk, block, dataOut) != EXT2_SUCCESS)
      return EXT2_BLOCK_READ_FAILURE;
    dataOut += blockSize;
  }
  return EXT2_SUCCESS;
}

ext2_STATUS ext2_Inode_getInfo(inodeOut, disk, inodeNumber)
  ext2_Inode *inodeOut;
  ext2_Disk *disk;
  uint32_t inodeNumber;
{
  uint32_t blockGroup = (inodeNumber - EXT2_INODE_START) /
                        disk->superblock.base.inodesPerBlockGroup;
  if(blockGroup > disk->numBlockGroups)
    return EXT2_INVALID_INODE;
  uint32_t inodeTableIndex = (inodeNumber - EXT2_INODE_START) %
                             disk->superblock.base.inodesPerBlockGroup;
  uint32_t inodeSize = disk->superblock.base.versionMajor >= 1 ?
                       disk->superblock.extension.sizeofInode :
                       EXT2_PRE_MAJ_1_INODE_SIZE;
  uint32_t tableLoc =
    disk->blockGroupDescriptorTable[blockGroup].inodeTableLocation;
  uint32_t block = tableLoc + inodeTableIndex * inodeSize / disk->blockSize;

  ext2_Inode *buffer;
  if(!(buffer = malloc(disk->blockSize)))
    return EXT2_INODE_READ_FAILURE;

  if(ext2_Disk_readBlock(disk, block, buffer) != EXT2_SUCCESS) {
    free(buffer);
    return EXT2_INODE_READ_FAILURE;
  }

  uint32_t bufferOffset = (inodeTableIndex * inodeSize) %
                          disk->blockSize / sizeof(ext2_Inode);
  memcpy(inodeOut, buffer + bufferOffset, sizeof(ext2_Inode));

  free(buffer);
  return EXT2_SUCCESS;
}

ext2_STATUS ext2_Inode_readData(inode, disk, offset, size, dataOut)
  ext2_Inode *inode;
  ext2_Disk *disk;
  uint32_t offset;
  uint32_t size;
  void *dataOut;
{
  uint32_t blocksNeeded =
    (offset % disk->blockSize ? 1 : 0) +
    (size % disk->blockSize ? 1 : 0) +
    (size / disk->blockSize);
  #ifdef VERBOSE
  printf("Blocks needed = %u\n", blocksNeeded);
  #endif
  uint32_t startBlock = offset / disk->blockSize;
  void *tmpBuffer = malloc(disk->blockSize);
  if(!tmpBuffer)
    return EXT2_BUFFER_MALLOC_FAILURE;

  uint32_t currentBlockOffset = offset % disk->blockSize;

  uint32_t currentBlock;
  for(currentBlock = startBlock; currentBlock < blocksNeeded + startBlock;
      currentBlock++) {
    if(currentBlock > EXT2_INODE_NUM_DIRECT_POINTERS)
      return EXT2_OUT_OF_RANGE;

    uint32_t block = inode->directBlockPointers[currentBlock];
    uint32_t bytesRead = disk->blockSize - currentBlockOffset;

    if(ext2_Disk_readBlock(disk, block, tmpBuffer) != EXT2_SUCCESS) {
      free(tmpBuffer);
      return EXT2_BUFFER_READ_FAILURE;
    }

    memcpy(dataOut, tmpBuffer, MIN(size, disk->blockSize));

    dataOut += bytesRead;
    size -= bytesRead;
    currentBlockOffset = 0;
  }

  free(tmpBuffer);
  return EXT2_SUCCESS;
}

