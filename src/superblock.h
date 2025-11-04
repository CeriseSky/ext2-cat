#ifndef _SUPERBLOCK_H_
#define _SUPERBLOCK_H_

#include <stdint.h>

typedef struct {
  uint32_t totalInodes;
  uint32_t totalBlocks;
  uint32_t numReservedBlocks;
  uint32_t numUnallocatedBlocks;
  uint32_t numUnallocatedInodes;
  uint32_t startingBlock; /* also the block that the superblock is in */
  uint32_t blockSizePower; /* blockSize = 1024 << blockSizePower */
  uint32_t fragmentSizePower; /* fragmentSize = 1024 << fragmentSizePower */
  uint32_t blocksPerGroup;
  uint32_t fragmentsPerBlockGroup;
  uint32_t inodesPerBlockGroup;
  uint32_t lastMountTimePOSIX;
  uint32_t lastWriteTimePOSIX;
  uint16_t numUncheckedMounts;
  uint16_t maxUncheckedMounts;
  uint16_t signature;
  uint16_t state;
  uint16_t errorHandlingMethod;
  uint16_t versionMinor;
  uint32_t lastCheckTimePOSIX;
  uint32_t checkIntervalPOSIX;
  uint32_t vendorID;
  uint32_t versionMajor;
  uint16_t reservedUser;  /* reserved blocks are accessible by this user */
  uint16_t reservedGroup;
} __attribute__((packed)) ext2_SuperblockBase;

#define EXT2_PRE_MAJ_1_FIRST_NON_RESERVED_INODE 11
#define EXT2_PRE_MAJ_1_INODE_SIZE 128

/* needed for major versions 1 and higher */
typedef struct {
  uint32_t numReservedInodes;
  uint16_t sizeofInode;
  uint16_t currentBlockGroup; /* used if this is a backup superblock */
  uint32_t optionalFeatures;
  uint32_t requiredFeatures;
  uint32_t writeRequiredFeatures;
  uint8_t UUID[16];
  char volumeName[16];
  char lastMountPath[64];
  uint32_t compressionAlgorithms;
  uint8_t filePreallocatedBlocks;
  uint8_t directoryPreallocatedBlocks;
  uint16_t _unused;
  char journalID[16];
  uint32_t journalInode;
  uint32_t journalDevice;
  uint32_t orphanInodeListHead;
} __attribute__((packed)) ext2_SuperblockExtension;

typedef struct {
  ext2_SuperblockBase base;
  ext2_SuperblockExtension extension;
} __attribute__((packed)) ext2_Maj1Superblock;

enum ext2_STATE {
  EXT2_STATE_CLEAN = 1,
  EXT2_STATE_ERRORS,
};

enum ext2_ERROR_HANDLING_METHOD {
  EXT2_IGNORE_ERRORS = 1,
  EXT2_REMOUNT_RO,
  EXT2_PANIC,
};

enum ext2_OPTIONAL_FEATURES {
  EXT2_OPT_PREALLOCATE_DIRECTORIES = 1 << 0,
  EXT2_OPT_AFS_SERVER_NODES = 1 << 1,
  EXT2_OPT_JOURNAL_EXISTS = 1 << 2,
  EXT2_OPT_EXTENDED_INODES = 1 << 3,
  EXT2_OPT_RESIZABLE = 1 << 4,
  EXT2_OPT_HASH_INDEX_DIRECTORIES = 1 << 5,
};

enum ext2_REQUIRED_FEATURES {
  EXT2_REQ_COMPRESSION = 1 << 0,
  EXT2_REQ_DIRECTORY_TYPES = 1 << 1,
  EXT2_REQ_REPLAY_JOURNAL = 1 << 2,
  EXT2_REQ_JOURNAL_DEVICE = 1 << 3,
};

/* file system is read-only if it uses these features and they aren't
   implemented */
enum ext2_WRITE_REQUIRED_FEATURES {
  EXT2_SPARSE_CONSTRUCTS = 1 << 0, /* refers to superblocks and block
                                      descriptors */
  EXT2_64_BIT_FILE_SIZES = 1 << 1,
  EXT2_BINARY_TREE_DIRECTORIES = 1 << 2,
};

#define EXT2_SIGNATURE 0xef53

#define SUPERBLOCK_OFFSET 1024
#define SUPERBLOCK_SIZE 1024
#define SUPERBLOCK_END (SUPERBLOCK_OFFSET+SUPERBLOCK_SIZE)

#endif

