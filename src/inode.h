#ifndef _INODE_H_
#define _INODE_H_

#include <stdint.h>

#define EXT2_INODE_START 1 /* inodes start from 1 instead of 0 */

#define EXT2_INODE_NUM_DIRECT_POINTERS 12

typedef struct {
  uint16_t typePermissions; /* as in contains type and permission info */
  uint16_t userID;
  uint32_t sizeLow;
  uint32_t lastAccessTimePOSIX;
  uint32_t creationTimePOSIX;
  uint32_t modificationTimePOSIX;
  uint32_t deletionTimePOSIX;
  uint16_t groupID;
  uint16_t numHardLinks;
  uint32_t numSectorsUsed;
  uint32_t flags;
  union {
    uint32_t hurdTranslator;
    uint32_t otherReserved;
  } __attribute__((packed)) osSpecific1;
  uint32_t directBlockPointers[EXT2_INODE_NUM_DIRECT_POINTERS];
  uint32_t singlyIndirectBlockPointer; /* points to block containing block
                                          pointers */
  uint32_t doublyIndirectBlockPointer; /* points to block containing
                                          single-indirect block pointers */
  uint32_t triplyIndirectBlockPointer; /* you get the idea */
  uint32_t generationNumber;
  uint32_t extendedAttributeBlock;     /* v1.0+ */
  uint32_t sizeHigh;                   /* v1.0+ */
  uint32_t fragmentLocation;
  union {
    uint8_t _otherReserved[12];
    struct {
      uint8_t fragmentNumber;
      uint8_t fragmentSize;
      uint16_t _reserved1;
      uint16_t userIDHigh;
      uint16_t groupIDHigh;
      uint32_t _reserved2;
    } __attribute__((packed)) linux;
    struct {
      uint8_t fragmentNumber;
      uint8_t fragmentSize;
      uint16_t typePermissionsHigh;
      uint16_t userIDHigh;
      uint16_t groupIDHigh;
      uint32_t authorUID;
    } __attribute__((packed)) hurd;
    struct {
      uint8_t fragmentNumber;
      uint8_t fragmentSize;
      uint8_t _reserved[10];
    } __attribute__((packed)) masix;
  } __attribute__((packed)) osSpecific2;
} __attribute__((packed)) ext2_Inode;
#define EXT2_PRE_MAJ_1_INODE_SIZE 128

enum ext2_TYPE_PERMISSIONS {
  EXT2_UNIX_SOCKET = 0xC000,
  EXT2_TYPE_SYMLINK = 0xA000,
  EXT2_TYPE_FILE = 0x8000,
  EXT2_TYPE_BLKDEV = 0x6000,
  EXT2_TYPE_DIRECTORY = 1 << 14,
  EXT2_TYPE_CHRDEV = 1 << 13,
  EXT2_TYPE_FIFO = 1 << 12,
  EXT2_PERM_SET_USR = 1 << 11,
  EXT2_PERM_SET_GRP = 1 << 10,
  EXT2_PERM_STICKY = 1 << 9,
  EXT2_PERM_R_USR = 1 << 8,
  EXT2_PERM_W_USR = 1 << 7,
  EXT2_PERM_X_USR = 1 << 6,
  EXT2_PERM_R_GRP = 1 << 5,
  EXT2_PERM_W_GRP = 1 << 4,
  EXT2_PERM_X_GRP = 1 << 3,
  EXT2_PERM_R_OTH = 1 << 2,
  EXT2_PERM_W_OTH = 1 << 1,
  EXT2_PERM_X_OTH = 1 << 0,
};

enum ext2_INODE_FLAGS {
  EXT2_SECURE_DELETE = 1 << 0,
  EXT2_KEEP_DELETED_COPY = 1 << 1,
  EXT2_FILE_COMPRESSION = 1 << 2,
  EXT2_SYNC_UPDATES = 1 << 3,
  EXT2_IMMUTABLE_FILE = 1 << 4,
  EXT2_APPEND_ONLY = 1 << 5,
  EXT2_DUMP_HIDDEN = 1 << 6,
  EXT2_STATIC_ACCESS_TIME = 1 << 7,

  EXT2_HASH_INDEXED_DIRECTORY = 1 << 16,
  EXT2_AFS_DIRECTORY = 1 << 17,
  EXT2_JOURNAL_FILE_DATA = 1 << 18,
};

#define EXT2_ROOT_DIR_INODE 2

#endif

