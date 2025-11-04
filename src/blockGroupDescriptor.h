#ifndef _BLOCK_GROUP_DESCRIPTOR_H_
#define _BLOCK_GROUP_DESCRIPTOR_H_

#include <stdint.h>

typedef struct {
  uint32_t blockUsageBitmapLocation;
  uint32_t inodeUsageBitmapLocation;
  uint32_t inodeTableLocation;
  uint16_t numUnallocatedBlocks;
  uint16_t numUnallocatedInodes;
  uint16_t numDirectories;
  uint8_t _unused[14];
} __attribute__((packed)) ext2_blockGroupDescriptor;

#endif

