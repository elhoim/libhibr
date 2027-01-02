/*
 * Tools mount fuse functions test program
 *
 * Copyright (C) 2012-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_FCNTL_H ) || defined( WINAPI )
#include <fcntl.h>
#endif

#if defined( HAVE_LIMITS_H ) || defined( WINAPI )
#include <limits.h>
#endif

#include <stdio.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "hibr_test_functions.h"
#include "hibr_test_libbfio.h"
#include "hibr_test_libcerror.h"
#include "hibr_test_libhibr.h"
#include "hibr_test_macros.h"
#include "hibr_test_memory.h"
#include "hibr_test_unused.h"

#include "../hibrtools/mount_file_entry.h"
#include "../hibrtools/mount_file_system.h"
#include "../hibrtools/mount_fuse.h"
#include "../hibrtools/mount_handle.h"

/* The mount handle used by the mount fuse functions, normally defined by hibrmount
 */
mount_handle_t *hibrmount_mount_handle = NULL;

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

#define HIBR_TEST_TOOLS_MOUNT_FUSE_FILENAME		_SYSTEM_STRING( "hibr_test_tools_mount_fuse.tmp" )
#define HIBR_TEST_TOOLS_MOUNT_FUSE_MEDIA_SIZE		8192
#define HIBR_TEST_TOOLS_MOUNT_FUSE_MAXIMUM_ENTRIES	4

/* The timestamp in nanoseconds, which corresponds to 1234567890.123456789 seconds
 */
#define HIBR_TEST_TOOLS_MOUNT_FUSE_TIMESTAMP		1234567890123456789LL

#if defined( __APPLE__ )
#define HIBR_TEST_TOOLS_MOUNT_FUSE_STAT_VALUE( stat_info, name ) \
	( stat_info ).name
#else
#define HIBR_TEST_TOOLS_MOUNT_FUSE_STAT_VALUE( stat_info, name ) \
	( stat_info ).st_ ## name
#endif

/* The functions of which the failure can be injected
 */
enum HIBR_TEST_FAILING_FUNCTIONS
{
	HIBR_TEST_FAIL_GET_SIZE = 1,
	HIBR_TEST_FAIL_GET_FILE_MODE,
	HIBR_TEST_FAIL_GET_ACCESS_TIME,
	HIBR_TEST_FAIL_GET_MODIFICATION_TIME,
	HIBR_TEST_FAIL_GET_INODE_CHANGE_TIME,
	HIBR_TEST_FAIL_GET_NAME_SIZE,
	HIBR_TEST_FAIL_GET_NAME,
	HIBR_TEST_FAIL_GET_SIZE_MAXIMUM,
	HIBR_TEST_FAIL_GET_PARENT_FILE_ENTRY,
	HIBR_TEST_FAIL_FILE_ENTRY_FREE,
	HIBR_TEST_FAIL_MOUNT_HANDLE_CLOSE,
	HIBR_TEST_FAIL_MOUNT_HANDLE_FREE
};

/* Wraps mount_file_entry_get_size
 * The function is always called and the failure is injected into its result
 * Returns the result of mount_file_entry_get_size or -1 if the failure is injected
 */
int hibr_test_mount_file_entry_get_size(
     mount_file_entry_t *file_entry,
     size64_t *size,
     libcerror_error_t **error )
{
	int result = 0;

	result = mount_file_entry_get_size(
	          file_entry,
	          size,
	          error );

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_GET_SIZE,
	     error ) != 0 )
	{
		return( -1 );
	}
	/* A size that does not fit in the stat information
	 */
	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_GET_SIZE_MAXIMUM,
	     NULL ) != 0 )
	{
		*size = (size64_t) UINT64_MAX;
	}
	return( result );
}

/* Wraps mount_file_entry_get_file_mode
 * The function is always called and the failure is injected into its result
 * Returns the result of mount_file_entry_get_file_mode or -1 if the failure is injected
 */
int hibr_test_mount_file_entry_get_file_mode(
     mount_file_entry_t *file_entry,
     uint16_t *file_mode,
     libcerror_error_t **error )
{
	int result = 0;

	result = mount_file_entry_get_file_mode(
	          file_entry,
	          file_mode,
	          error );

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_GET_FILE_MODE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( result );
}

/* Wraps mount_file_entry_get_access_time
 * The function is always called and the failure is injected into its result
 * Returns the result of mount_file_entry_get_access_time or -1 if the failure is injected
 */
int hibr_test_mount_file_entry_get_access_time(
     mount_file_entry_t *file_entry,
     uint64_t *access_time,
     libcerror_error_t **error )
{
	int result = 0;

	result = mount_file_entry_get_access_time(
	          file_entry,
	          access_time,
	          error );

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_GET_ACCESS_TIME,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( result );
}

/* Wraps mount_file_entry_get_modification_time
 * The function is always called and the failure is injected into its result
 * Returns the result of mount_file_entry_get_modification_time or -1 if the failure is injected
 */
int hibr_test_mount_file_entry_get_modification_time(
     mount_file_entry_t *file_entry,
     uint64_t *modification_time,
     libcerror_error_t **error )
{
	int result = 0;

	result = mount_file_entry_get_modification_time(
	          file_entry,
	          modification_time,
	          error );

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_GET_MODIFICATION_TIME,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( result );
}

/* Wraps mount_file_entry_get_inode_change_time
 * The function is always called and the failure is injected into its result
 * Returns the result of mount_file_entry_get_inode_change_time or -1 if the failure is injected
 */
int hibr_test_mount_file_entry_get_inode_change_time(
     mount_file_entry_t *file_entry,
     uint64_t *inode_change_time,
     libcerror_error_t **error )
{
	int result = 0;

	result = mount_file_entry_get_inode_change_time(
	          file_entry,
	          inode_change_time,
	          error );

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_GET_INODE_CHANGE_TIME,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( result );
}

/* Wraps mount_file_entry_get_name_size
 * The function is always called and the failure is injected into its result
 * Returns the result of mount_file_entry_get_name_size or -1 if the failure is injected
 */
int hibr_test_mount_file_entry_get_name_size(
     mount_file_entry_t *file_entry,
     size_t *string_size,
     libcerror_error_t **error )
{
	int result = 0;

	result = mount_file_entry_get_name_size(
	          file_entry,
	          string_size,
	          error );

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_GET_NAME_SIZE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( result );
}

/* Wraps mount_file_entry_get_name
 * The function is always called and the failure is injected into its result
 * Returns the result of mount_file_entry_get_name or -1 if the failure is injected
 */
int hibr_test_mount_file_entry_get_name(
     mount_file_entry_t *file_entry,
     system_character_t *string,
     size_t string_size,
     libcerror_error_t **error )
{
	int result = 0;

	result = mount_file_entry_get_name(
	          file_entry,
	          string,
	          string_size,
	          error );

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_GET_NAME,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( result );
}

/* Wraps mount_file_entry_get_parent_file_entry
 * Returns the result of mount_file_entry_get_parent_file_entry or -1 if the failure is injected
 */
int hibr_test_mount_file_entry_get_parent_file_entry(
     mount_file_entry_t *file_entry,
     mount_file_entry_t **parent_file_entry,
     libcerror_error_t **error )
{
	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_GET_PARENT_FILE_ENTRY,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( mount_file_entry_get_parent_file_entry(
	         file_entry,
	         parent_file_entry,
	         error ) );
}

/* Wraps mount_file_entry_free
 * The function is always called and the failure is injected into its result
 * Returns the result of mount_file_entry_free or -1 if the failure is injected
 */
int hibr_test_mount_file_entry_free(
     mount_file_entry_t **file_entry,
     libcerror_error_t **error )
{
	int result = 0;

	result = mount_file_entry_free(
	          file_entry,
	          error );

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_FILE_ENTRY_FREE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( result );
}

/* Wraps mount_handle_close
 * The function is always called and the failure is injected into its result
 * Returns the result of mount_handle_close or -1 if the failure is injected
 */
int hibr_test_mount_handle_close(
     mount_handle_t *mount_handle,
     libcerror_error_t **error )
{
	int result = 0;

	result = mount_handle_close(
	          mount_handle,
	          error );

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_MOUNT_HANDLE_CLOSE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( result );
}

/* Wraps mount_handle_free
 * The function is always called and the failure is injected into its result
 * Returns the result of mount_handle_free or -1 if the failure is injected
 */
int hibr_test_mount_handle_free(
     mount_handle_t **mount_handle,
     libcerror_error_t **error )
{
	int result = 0;

	result = mount_handle_free(
	          mount_handle,
	          error );

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_MOUNT_HANDLE_FREE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( result );
}

typedef struct hibr_test_tools_mount_fuse_directory hibr_test_tools_mount_fuse_directory_t;

struct hibr_test_tools_mount_fuse_directory
{
	/* The number of entries
	 */
	int number_of_entries;

	/* The number of entries that fit in the directory
	 */
	int maximum_number_of_entries;

	/* The names of the entries
	 */
	char names[ HIBR_TEST_TOOLS_MOUNT_FUSE_MAXIMUM_ENTRIES ][ 16 ];

	/* The stat information of the entries
	 */
	mount_fuse_stat_t stat_info[ HIBR_TEST_TOOLS_MOUNT_FUSE_MAXIMUM_ENTRIES ];
};

/* Fills a directory entry
 * Returns 0 if successful or 1 if the directory is full
 */
#if defined( HAVE_LIBFUSE3 )
int hibr_test_tools_mount_fuse_filler(
     void *buffer,
     const char *name,
     const mount_fuse_stat_t *stat_info,
     off_t offset HIBR_TEST_ATTRIBUTE_UNUSED,
     enum fuse_fill_dir_flags flags HIBR_TEST_ATTRIBUTE_UNUSED )
#else
int hibr_test_tools_mount_fuse_filler(
     void *buffer,
     const char *name,
     const mount_fuse_stat_t *stat_info,
     off_t offset HIBR_TEST_ATTRIBUTE_UNUSED )
#endif
{
	hibr_test_tools_mount_fuse_directory_t *directory = NULL;
	size_t name_length                                = 0;

	HIBR_TEST_UNREFERENCED_PARAMETER( offset )
#if defined( HAVE_LIBFUSE3 )
	HIBR_TEST_UNREFERENCED_PARAMETER( flags )
#endif

	directory = (hibr_test_tools_mount_fuse_directory_t *) buffer;

	if( ( directory->number_of_entries >= directory->maximum_number_of_entries )
	 || ( directory->number_of_entries >= HIBR_TEST_TOOLS_MOUNT_FUSE_MAXIMUM_ENTRIES ) )
	{
		return( 1 );
	}
	name_length = narrow_string_length(
	               name );

	if( name_length >= 16 )
	{
		return( 1 );
	}
	if( memory_copy(
	     directory->names[ directory->number_of_entries ],
	     name,
	     name_length + 1 ) == NULL )
	{
		return( 1 );
	}
	if( memory_copy(
	     &( directory->stat_info[ directory->number_of_entries ] ),
	     stat_info,
	     sizeof( mount_fuse_stat_t ) ) == NULL )
	{
		return( 1 );
	}
	directory->number_of_entries++;

	return( 0 );
}

/* Reads a directory, which first empties it
 * Returns the result of mount_fuse_readdir
 */
int hibr_test_tools_mount_fuse_read_directory(
     const char *path,
     hibr_test_tools_mount_fuse_directory_t *directory,
     struct fuse_file_info *file_info )
{
	directory->number_of_entries = 0;

#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_readdir(
	         path,
	         (void *) directory,
	         (mount_fuse_fill_dir_t) hibr_test_tools_mount_fuse_filler,
	         0,
	         file_info,
	         (enum fuse_readdir_flags) 0 ) );
#else
	return( mount_fuse_readdir(
	         path,
	         (void *) directory,
	         (mount_fuse_fill_dir_t) hibr_test_tools_mount_fuse_filler,
	         0,
	         file_info ) );
#endif
}

/* Retrieves the attributes of a path
 * Returns the result of mount_fuse_getattr
 */
int hibr_test_tools_mount_fuse_get_attributes(
     const char *path,
     mount_fuse_stat_t *stat_info )
{
#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_getattr(
	         path,
	         stat_info,
	         NULL ) );
#else
	return( mount_fuse_getattr(
	         path,
	         stat_info ) );
#endif
}

/* Creates a mount handle for a hibernation file fixture
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_mount_fuse_open_mount_handle(
     mount_handle_t **mount_handle )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = hibr_test_write_file_fixture(
	          "hibr_test_tools_mount_fuse.tmp",
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          mount_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_path_prefix(
	          *mount_handle,
	          _SYSTEM_STRING( "/hibr" ),
	          6,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          *mount_handle,
	          HIBR_TEST_TOOLS_MOUNT_FUSE_FILENAME,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	( *mount_handle )->file_system->mounted_timestamp = HIBR_TEST_TOOLS_MOUNT_FUSE_TIMESTAMP;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Closes and frees a mount handle, which is also freed if it cannot be closed
 * Returns 1 if successful or -1 on error
 */
int hibr_test_tools_mount_fuse_close_mount_handle(
     mount_handle_t **mount_handle,
     libcerror_error_t **error )
{
	int result = 1;

	if( mount_handle_close(
	     *mount_handle,
	     error ) != 0 )
	{
		result = -1;
	}
	if( mount_handle_free(
	     mount_handle,
	     error ) != 1 )
	{
		result = -1;
	}
	return( result );
}

/* Checks the values of the stat information of the root directory or a file
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_mount_fuse_check_stat_info(
     mount_fuse_stat_t *stat_info,
     int is_directory )
{
	int64_t expected_size        = HIBR_TEST_TOOLS_MOUNT_FUSE_MEDIA_SIZE;
	int expected_mode            = 0x8000 | 0444;
	int expected_number_of_links = 1;

	if( is_directory != 0 )
	{
		expected_size            = 0;
		expected_mode            = 0x4000 | 0555;
		expected_number_of_links = 2;
	}
	HIBR_TEST_ASSERT_EQUAL_INT64(
	 "stat_info->st_size",
	 (int64_t) HIBR_TEST_TOOLS_MOUNT_FUSE_STAT_VALUE( *stat_info, size ),
	 expected_size );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "stat_info->st_mode",
	 (int) HIBR_TEST_TOOLS_MOUNT_FUSE_STAT_VALUE( *stat_info, mode ),
	 expected_mode );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "stat_info->st_nlink",
	 (int) HIBR_TEST_TOOLS_MOUNT_FUSE_STAT_VALUE( *stat_info, nlink ),
	 expected_number_of_links );

#if !defined( __APPLE__ )
	HIBR_TEST_ASSERT_EQUAL_INT64(
	 "stat_info->st_atime",
	 (int64_t) stat_info->st_atime,
	 (int64_t) 1234567890 );

	HIBR_TEST_ASSERT_EQUAL_INT64(
	 "stat_info->st_ctime",
	 (int64_t) stat_info->st_ctime,
	 (int64_t) 1234567890 );

	HIBR_TEST_ASSERT_EQUAL_INT64(
	 "stat_info->st_mtime",
	 (int64_t) stat_info->st_mtime,
	 (int64_t) 1234567890 );

#endif
	return( 1 );

on_error:
	return( 0 );
}

/* Tests the mount_fuse_set_stat_info and mount_fuse_filldir functions
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_mount_fuse_set_stat_info(
     void )
{
	hibr_test_tools_mount_fuse_directory_t directory;
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error = NULL;
	void *memset_result      = NULL;
	int result               = 0;

	memset_result = memory_set(
	                 &stat_info,
	                 0,
	                 sizeof( mount_fuse_stat_t ) );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 &directory,
	                 0,
	                 sizeof( hibr_test_tools_mount_fuse_directory_t ) );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	directory.maximum_number_of_entries = 1;

	/* Test regular cases
	 */
	result = mount_fuse_set_stat_info(
	          &stat_info,
	          HIBR_TEST_TOOLS_MOUNT_FUSE_MEDIA_SIZE,
	          0x8000 | 0444,
	          HIBR_TEST_TOOLS_MOUNT_FUSE_TIMESTAMP,
	          HIBR_TEST_TOOLS_MOUNT_FUSE_TIMESTAMP,
	          HIBR_TEST_TOOLS_MOUNT_FUSE_TIMESTAMP,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = hibr_test_tools_mount_fuse_check_stat_info(
	          &stat_info,
	          0 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( STAT_HAVE_NSEC ) && !defined( __APPLE__ )
	HIBR_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_mtime_nsec",
	 (int64_t) stat_info.st_mtime_nsec,
	 (int64_t) 123456789 );
#endif
	/* Test error cases
	 */
	result = mount_fuse_set_stat_info(
	          NULL,
	          0,
	          0,
	          0,
	          0,
	          0,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          (size64_t) INT64_MAX + 1,
	          0,
	          0,
	          0,
	          0,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_fuse_filldir(
	          &directory,
	          NULL,
	          ".",
	          &stat_info,
	          NULL,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test mount_fuse_filldir without a file entry
	 */
	result = mount_fuse_filldir(
	          &directory,
	          hibr_test_tools_mount_fuse_filler,
	          "..",
	          &stat_info,
	          NULL,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 1 );

	result = narrow_string_compare(
	          directory.names[ 0 ],
	          "..",
	          3 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_mode",
	 (int) HIBR_TEST_TOOLS_MOUNT_FUSE_STAT_VALUE( stat_info, mode ),
	 0 );

	/* Test mount_fuse_filldir with a full directory
	 */
	result = mount_fuse_filldir(
	          &directory,
	          hibr_test_tools_mount_fuse_filler,
	          "..",
	          &stat_info,
	          NULL,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_HIBR_TEST_MEMORY )
	/* Test mount_fuse_filldir with memset failing
	 */
	directory.number_of_entries           = 0;
	hibr_test_memset_attempts_before_fail = 0;

	result = mount_fuse_filldir(
	          &directory,
	          hibr_test_tools_mount_fuse_filler,
	          "..",
	          &stat_info,
	          NULL,
	          &error );

	if( hibr_test_memset_attempts_before_fail != -1 )
	{
		hibr_test_memset_attempts_before_fail = -1;
	}
	else
	{
		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "directory.number_of_entries",
		 directory.number_of_entries,
		 0 );

		HIBR_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_HIBR_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the mount_fuse_open, mount_fuse_read and mount_fuse_release functions
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_mount_fuse_open_read_release(
     void )
{
	struct fuse_file_info file_info;
	char buffer[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	if( memory_set(
	     &file_info,
	     0,
	     sizeof( struct fuse_file_info ) ) == NULL )
	{
		return( 0 );
	}
	result = hibr_test_tools_mount_fuse_open_mount_handle(
	          &hibrmount_mount_handle );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_info.flags = O_RDONLY;

	/* Test error cases of mount_fuse_open
	 */
	result = mount_fuse_open(
	          NULL,
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/hibr1",
	          NULL );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	file_info.flags = O_WRONLY;

	result = mount_fuse_open(
	          "/hibr1",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EACCES );

	HIBR_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	file_info.flags = O_RDONLY;

	result = mount_fuse_open(
	          "",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	/* Test regular cases
	 */
	result = mount_fuse_open(
	          "/hibr1",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	HIBR_TEST_ASSERT_NOT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	/* Test mount_fuse_open with the file handle already set
	 */
	result = mount_fuse_open(
	          "/hibr1",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_read at an offset in the second page
	 */
	result = mount_fuse_read(
	          "/hibr1",
	          buffer,
	          16,
	          4096 + 100,
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 16 );

	HIBR_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 0 ]",
	 (uint8_t) buffer[ 0 ],
	 100 );

	HIBR_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 15 ]",
	 (uint8_t) buffer[ 15 ],
	 115 );

	/* Test mount_fuse_read at the end of the data
	 */
	result = mount_fuse_read(
	          "/hibr1",
	          buffer,
	          16,
	          HIBR_TEST_TOOLS_MOUNT_FUSE_MEDIA_SIZE - 4,
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 4 );

	result = mount_fuse_read(
	          "/hibr1",
	          buffer,
	          16,
	          HIBR_TEST_TOOLS_MOUNT_FUSE_MEDIA_SIZE,
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases of mount_fuse_read
	 */
	result = mount_fuse_read(
	          NULL,
	          buffer,
	          16,
	          0,
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/hibr1",
	          buffer,
	          (size_t) INT_MAX + 1,
	          0,
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/hibr1",
	          buffer,
	          16,
	          0,
	          NULL );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/hibr1",
	          buffer,
	          16,
	          -1,
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	/* Test mount_fuse_release
	 */
	result = mount_fuse_release(
	          NULL,
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/hibr1",
	          NULL );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/hibr1",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	HIBR_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	/* Test mount_fuse_release without a file handle
	 */
	result = mount_fuse_release(
	          "/hibr1",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_read(
	          "/hibr1",
	          buffer,
	          16,
	          0,
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = hibr_test_tools_mount_fuse_close_mount_handle(
	          &hibrmount_mount_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_info.fh != 0 )
	{
		mount_fuse_release(
		 "/",
		 &file_info );
	}
	if( hibrmount_mount_handle != NULL )
	{
		hibr_test_tools_mount_fuse_close_mount_handle(
		 &hibrmount_mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_fuse_opendir, mount_fuse_readdir and mount_fuse_releasedir functions
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_mount_fuse_directory(
     void )
{
	hibr_test_tools_mount_fuse_directory_t directory;
	struct fuse_file_info file_info;

	libcerror_error_t *error = NULL;
	void *memset_result      = NULL;
	int entry_index          = 0;
	int result               = 0;

#if defined( HAVE_HIBR_TEST_MEMORY )
	int test_number          = 0;
#endif

	if( memory_set(
	     &file_info,
	     0,
	     sizeof( struct fuse_file_info ) ) == NULL )
	{
		return( 0 );
	}
	result = hibr_test_tools_mount_fuse_open_mount_handle(
	          &hibrmount_mount_handle );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memset_result = memory_set(
	                 &directory,
	                 0,
	                 sizeof( hibr_test_tools_mount_fuse_directory_t ) );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	directory.maximum_number_of_entries = HIBR_TEST_TOOLS_MOUNT_FUSE_MAXIMUM_ENTRIES;

	/* Test error cases of mount_fuse_opendir
	 */
	result = mount_fuse_opendir(
	          NULL,
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          NULL );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test regular cases of mount_fuse_readdir
	 */
	result = hibr_test_tools_mount_fuse_read_directory(
	          "/",
	          &directory,
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 3 );

	result = narrow_string_compare(
	          directory.names[ 0 ],
	          ".",
	          2 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          directory.names[ 1 ],
	          "..",
	          3 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          directory.names[ 2 ],
	          "hibr1",
	          6 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = hibr_test_tools_mount_fuse_check_stat_info(
	          &( directory.stat_info[ 0 ] ),
	          1 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = hibr_test_tools_mount_fuse_check_stat_info(
	          &( directory.stat_info[ 2 ] ),
	          0 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases of mount_fuse_readdir
	 */
	result = hibr_test_tools_mount_fuse_read_directory(
	          NULL,
	          &directory,
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = hibr_test_tools_mount_fuse_read_directory(
	          "/",
	          &directory,
	          NULL );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_readdir with a directory that is full at ".", ".." and the file
	 */
	for( entry_index = 0;
	     entry_index < 3;
	     entry_index++ )
	{
		directory.maximum_number_of_entries = entry_index;

		result = hibr_test_tools_mount_fuse_read_directory(
		          "/",
		          &directory,
		          &file_info );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "directory.number_of_entries",
		 directory.number_of_entries,
		 entry_index );
	}
	/* Test mount_fuse_readdir of a file with a directory that is full at "..",
	 * where the parent file entry is the root directory
	 */
	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/hibr1",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	directory.maximum_number_of_entries = 1;

	result = hibr_test_tools_mount_fuse_read_directory(
	          "/hibr1",
	          &directory,
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 1 );

	result = mount_fuse_releasedir(
	          "/hibr1",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	directory.maximum_number_of_entries = HIBR_TEST_TOOLS_MOUNT_FUSE_MAXIMUM_ENTRIES;

#if defined( HAVE_HIBR_TEST_MEMORY )
	/* Test mount_fuse_readdir with malloc failing
	 * The first allocation is not checked since its failure returns the value of errno
	 */
	for( test_number = 1;
	     test_number < 16;
	     test_number++ )
	{
		hibr_test_malloc_attempts_before_fail = test_number;

		result = hibr_test_tools_mount_fuse_read_directory(
		          "/",
		          &directory,
		          &file_info );

		if( hibr_test_malloc_attempts_before_fail != -1 )
		{
			hibr_test_malloc_attempts_before_fail = -1;

			break;
		}
		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
	/* Test mount_fuse_readdir with the allocation of the stat information failing
	 */
	hibr_test_malloc_attempts_before_fail = 0;
	errno                                 = ENOMEM;

	result = hibr_test_tools_mount_fuse_read_directory(
	          "/",
	          &directory,
	          &file_info );

	if( hibr_test_malloc_attempts_before_fail != -1 )
	{
		hibr_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		HIBR_TEST_ASSERT_EQUAL_INT(
		 "directory.number_of_entries",
		 directory.number_of_entries,
		 0 );
	}
#endif /* defined( HAVE_HIBR_TEST_MEMORY ) */

	/* Test mount_fuse_readdir with a missing file in the file system
	 */
	result = mount_file_system_append_file(
	          hibrmount_mount_handle->file_system,
	          NULL,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = hibr_test_tools_mount_fuse_read_directory(
	          "/",
	          &directory,
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 3 );

	/* Test mount_fuse_readdir with an unsupported number of files
	 */
	for( entry_index = 2;
	     entry_index < 1000;
	     entry_index++ )
	{
		result = mount_file_system_append_file(
		          hibrmount_mount_handle->file_system,
		          NULL,
		          &error );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = hibr_test_tools_mount_fuse_read_directory(
	          "/",
	          &directory,
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 2 );

	/* Test mount_fuse_releasedir
	 */
	result = mount_fuse_releasedir(
	          NULL,
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          NULL );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	HIBR_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = hibr_test_tools_mount_fuse_read_directory(
	          "/",
	          &directory,
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Remove the missing files, so that the mount handle can be closed
	 */
	result = libcdata_array_resize(
	          hibrmount_mount_handle->file_system->files_array,
	          1,
	          NULL,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = hibr_test_tools_mount_fuse_close_mount_handle(
	          &hibrmount_mount_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_info.fh != 0 )
	{
		mount_fuse_releasedir(
		 "/",
		 &file_info );
	}
	if( hibrmount_mount_handle != NULL )
	{
		hibr_test_tools_mount_fuse_close_mount_handle(
		 &hibrmount_mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_fuse_getattr and mount_fuse_destroy functions
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_mount_fuse_getattr(
     void )
{
	mount_fuse_stat_t stat_info;
	hibr_test_tools_mount_fuse_directory_t directory;
	struct fuse_file_info file_info;

	libcerror_error_t *error  = NULL;
	libhibr_file_t *hibr_file = NULL;
	void *memset_result       = NULL;
	int result                = 0;

#if defined( HAVE_HIBR_TEST_MEMORY )
	int test_number           = 0;
#endif

	if( memory_set(
	     &file_info,
	     0,
	     sizeof( struct fuse_file_info ) ) == NULL )
	{
		return( 0 );
	}
	result = hibr_test_tools_mount_fuse_open_mount_handle(
	          &hibrmount_mount_handle );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = hibr_test_tools_mount_fuse_get_attributes(
	          "/",
	          &stat_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = hibr_test_tools_mount_fuse_check_stat_info(
	          &stat_info,
	          1 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = hibr_test_tools_mount_fuse_get_attributes(
	          "/hibr1",
	          &stat_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = hibr_test_tools_mount_fuse_check_stat_info(
	          &stat_info,
	          0 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = hibr_test_tools_mount_fuse_get_attributes(
	          "/nonexistent",
	          &stat_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = hibr_test_tools_mount_fuse_get_attributes(
	          "/hibr2",
	          &stat_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	/* Test error cases
	 */
	result = hibr_test_tools_mount_fuse_get_attributes(
	          NULL,
	          &stat_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = hibr_test_tools_mount_fuse_get_attributes(
	          "/",
	          NULL );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = hibr_test_tools_mount_fuse_get_attributes(
	          "",
	          &stat_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

#if defined( HAVE_HIBR_TEST_MEMORY )
	/* Test mount_fuse_getattr with malloc failing
	 */
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		hibr_test_malloc_attempts_before_fail = test_number;

		result = hibr_test_tools_mount_fuse_get_attributes(
		          "/hibr1",
		          &stat_info );

		if( hibr_test_malloc_attempts_before_fail != -1 )
		{
			hibr_test_malloc_attempts_before_fail = -1;

			break;
		}
		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -ENOENT );
	}
	/* Test mount_fuse_getattr with memset failing
	 * The result is not checked since it is the value of errno
	 */
	HIBR_TEST_TOOLS_MOUNT_FUSE_STAT_VALUE( stat_info, nlink ) = 99;
	hibr_test_memset_attempts_before_fail = 0;
	errno                                 = ENOMEM;

	result = hibr_test_tools_mount_fuse_get_attributes(
	          "/hibr1",
	          &stat_info );

	if( hibr_test_memset_attempts_before_fail != -1 )
	{
		hibr_test_memset_attempts_before_fail = -1;
	}
	else
	{
		HIBR_TEST_ASSERT_EQUAL_INT(
		 "stat_info.st_nlink",
		 (int) HIBR_TEST_TOOLS_MOUNT_FUSE_STAT_VALUE( stat_info, nlink ),
		 99 );
	}
#endif /* defined( HAVE_HIBR_TEST_MEMORY ) */

	/* Test mount_fuse_getattr and mount_fuse_readdir with a file that is closed,
	 * of which the size cannot be retrieved
	 */
	memset_result = memory_set(
	                 &directory,
	                 0,
	                 sizeof( hibr_test_tools_mount_fuse_directory_t ) );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	directory.maximum_number_of_entries = HIBR_TEST_TOOLS_MOUNT_FUSE_MAXIMUM_ENTRIES;

	result = mount_file_system_get_file_by_index(
	          hibrmount_mount_handle->file_system,
	          0,
	          &hibr_file,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libhibr_file_close(
	          hibr_file,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = hibr_test_tools_mount_fuse_get_attributes(
	          "/hibr1",
	          &stat_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = hibr_test_tools_mount_fuse_read_directory(
	          "/",
	          &directory,
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 2 );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libhibr_file_open(
	          hibr_file,
	          "hibr_test_tools_mount_fuse.tmp",
	          LIBHIBR_OPEN_READ,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test mount_fuse_destroy
	 */
	mount_fuse_destroy(
	 NULL );

	HIBR_TEST_ASSERT_IS_NULL(
	 "hibrmount_mount_handle",
	 hibrmount_mount_handle );

	/* Test mount_fuse_destroy without a mount handle
	 */
	mount_fuse_destroy(
	 NULL );

	HIBR_TEST_ASSERT_IS_NULL(
	 "hibrmount_mount_handle",
	 hibrmount_mount_handle );

	/* Test mount_fuse_destroy with a mount handle that cannot be closed
	 */
	result = hibr_test_tools_mount_fuse_open_mount_handle(
	          &hibrmount_mount_handle );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_append_file(
	          hibrmount_mount_handle->file_system,
	          NULL,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	mount_fuse_destroy(
	 NULL );

	/* The mount handle is not freed when it cannot be closed
	 */
	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "hibrmount_mount_handle",
	 hibrmount_mount_handle );

	result = mount_handle_free(
	          &hibrmount_mount_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_info.fh != 0 )
	{
		mount_fuse_releasedir(
		 "/",
		 &file_info );
	}
	if( hibrmount_mount_handle != NULL )
	{
		hibr_test_tools_mount_fuse_close_mount_handle(
		 &hibrmount_mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount fuse functions with internal functions failing
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_mount_fuse_internal_failures(
     void )
{
	hibr_test_tools_mount_fuse_directory_t directory;
	struct fuse_file_info file_info;
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	int result                   = 0;
	int test_number              = 0;

	/* The functions of which the failure makes mount_fuse_getattr fail
	 */
	int getattr_functions[ 7 ] = {
		HIBR_TEST_FAIL_GET_SIZE,
		HIBR_TEST_FAIL_GET_FILE_MODE,
		HIBR_TEST_FAIL_GET_ACCESS_TIME,
		HIBR_TEST_FAIL_GET_MODIFICATION_TIME,
		HIBR_TEST_FAIL_GET_INODE_CHANGE_TIME,
		HIBR_TEST_FAIL_GET_SIZE_MAXIMUM,
		HIBR_TEST_FAIL_FILE_ENTRY_FREE };

	/* The functions of which the failure makes mount_fuse_readdir fail,
	 * the number of calls before the failure and the number of entries read
	 */
	int readdir_functions[ 13 ][ 3 ] = {
		{ HIBR_TEST_FAIL_GET_SIZE, 0, 0 },
		{ HIBR_TEST_FAIL_GET_FILE_MODE, 0, 0 },
		{ HIBR_TEST_FAIL_GET_ACCESS_TIME, 0, 0 },
		{ HIBR_TEST_FAIL_GET_MODIFICATION_TIME, 0, 0 },
		{ HIBR_TEST_FAIL_GET_INODE_CHANGE_TIME, 0, 0 },
		{ HIBR_TEST_FAIL_GET_SIZE_MAXIMUM, 0, 0 },
		{ HIBR_TEST_FAIL_GET_PARENT_FILE_ENTRY, 0, 1 },
		/* The parent file entry is freed before the sub file entry,
		 * also for the root which has no parent
		 */
		{ HIBR_TEST_FAIL_FILE_ENTRY_FREE, 0, 2 },
		{ HIBR_TEST_FAIL_FILE_ENTRY_FREE, 1, 3 },
		{ HIBR_TEST_FAIL_GET_NAME_SIZE, 0, 2 },
		{ HIBR_TEST_FAIL_GET_NAME, 0, 2 },
		{ HIBR_TEST_FAIL_GET_SIZE, 1, 2 },
		{ HIBR_TEST_FAIL_GET_FILE_MODE, 1, 2 } };

	if( ( memory_set(
	       &file_info,
	       0,
	       sizeof( struct fuse_file_info ) ) == NULL )
	 || ( memory_set(
	       &directory,
	       0,
	       sizeof( hibr_test_tools_mount_fuse_directory_t ) ) == NULL ) )
	{
		return( 0 );
	}
	directory.maximum_number_of_entries = HIBR_TEST_TOOLS_MOUNT_FUSE_MAXIMUM_ENTRIES;

	result = hibr_test_tools_mount_fuse_open_mount_handle(
	          &hibrmount_mount_handle );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test mount_fuse_getattr
	 */
	for( test_number = 0;
	     test_number < 7;
	     test_number++ )
	{
		hibr_test_failing_function = getattr_functions[ test_number ];

		result = hibr_test_tools_mount_fuse_get_attributes(
		          "/hibr1",
		          &stat_info );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "hibr_test_failing_function",
		 hibr_test_failing_function,
		 HIBR_TEST_FAIL_NONE );
	}
	/* Test mount_fuse_readdir
	 */
	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	for( test_number = 0;
	     test_number < 13;
	     test_number++ )
	{
		hibr_test_failing_function  = readdir_functions[ test_number ][ 0 ];
		hibr_test_calls_before_fail = readdir_functions[ test_number ][ 1 ];

		result = hibr_test_tools_mount_fuse_read_directory(
		          "/",
		          &directory,
		          &file_info );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "directory.number_of_entries",
		 directory.number_of_entries,
		 readdir_functions[ test_number ][ 2 ] );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "hibr_test_failing_function",
		 hibr_test_failing_function,
		 HIBR_TEST_FAIL_NONE );
	}
	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test mount_fuse_readdir of a file with freeing the parent file entry failing
	 */
	result = mount_fuse_opendir(
	          "/hibr1",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	hibr_test_failing_function = HIBR_TEST_FAIL_FILE_ENTRY_FREE;

	result = hibr_test_tools_mount_fuse_read_directory(
	          "/hibr1",
	          &directory,
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 2 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_failing_function",
	 hibr_test_failing_function,
	 HIBR_TEST_FAIL_NONE );

	/* Test mount_fuse_releasedir and mount_fuse_release
	 */
	hibr_test_failing_function = HIBR_TEST_FAIL_FILE_ENTRY_FREE;

	result = mount_fuse_releasedir(
	          "/hibr1",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_failing_function",
	 hibr_test_failing_function,
	 HIBR_TEST_FAIL_NONE );

	HIBR_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	result = mount_fuse_opendir(
	          "/hibr1",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	hibr_test_failing_function = HIBR_TEST_FAIL_FILE_ENTRY_FREE;

	result = mount_fuse_release(
	          "/hibr1",
	          &file_info );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_failing_function",
	 hibr_test_failing_function,
	 HIBR_TEST_FAIL_NONE );

	/* Test mount_fuse_destroy, the mount handle remains if it fails to close
	 */
	hibr_test_failing_function = HIBR_TEST_FAIL_MOUNT_HANDLE_CLOSE;

	mount_fuse_destroy(
	 NULL );

	/* The mount handle is closed and only needs to be freed
	 */
	mount_handle           = hibrmount_mount_handle;
	hibrmount_mount_handle = NULL;

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_failing_function",
	 hibr_test_failing_function,
	 HIBR_TEST_FAIL_NONE );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "mount_handle",
	 mount_handle );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = hibr_test_tools_mount_fuse_open_mount_handle(
	          &hibrmount_mount_handle );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	hibr_test_failing_function = HIBR_TEST_FAIL_MOUNT_HANDLE_FREE;

	mount_fuse_destroy(
	 NULL );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_failing_function",
	 hibr_test_failing_function,
	 HIBR_TEST_FAIL_NONE );

	HIBR_TEST_ASSERT_IS_NULL(
	 "hibrmount_mount_handle",
	 hibrmount_mount_handle );

	return( 1 );

on_error:
	hibr_test_failing_function  = HIBR_TEST_FAIL_NONE;
	hibr_test_calls_before_fail = 0;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_info.fh != 0 )
	{
		mount_fuse_releasedir(
		 "/",
		 &file_info );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	if( hibrmount_mount_handle != NULL )
	{
		hibr_test_tools_mount_fuse_close_mount_handle(
		 &hibrmount_mount_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc HIBR_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] HIBR_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc HIBR_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] HIBR_TEST_ATTRIBUTE_UNUSED )
#endif
{
	HIBR_TEST_UNREFERENCED_PARAMETER( argc )
	HIBR_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

	HIBR_TEST_RUN(
	 "mount_fuse_set_stat_info",
	 hibr_test_tools_mount_fuse_set_stat_info );

	HIBR_TEST_RUN(
	 "mount_fuse_open_read_release",
	 hibr_test_tools_mount_fuse_open_read_release );

	HIBR_TEST_RUN(
	 "mount_fuse_directory",
	 hibr_test_tools_mount_fuse_directory );

	HIBR_TEST_RUN(
	 "mount_fuse_getattr",
	 hibr_test_tools_mount_fuse_getattr );

	HIBR_TEST_RUN(
	 "mount_fuse_internal_failures",
	 hibr_test_tools_mount_fuse_internal_failures );

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

	remove(
	 "hibr_test_tools_mount_fuse.tmp" );

	return( EXIT_SUCCESS );

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )
on_error:
	remove(
	 "hibr_test_tools_mount_fuse.tmp" );

	return( EXIT_FAILURE );
#endif
}
