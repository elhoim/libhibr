/*
 * Library file internal failures test program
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
#include <types.h>

#include <stdio.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "hibr_test_functions.h"
#include "hibr_test_libbfio.h"
#include "hibr_test_libcerror.h"
#include "hibr_test_libfcache.h"
#include "hibr_test_libfdata.h"
#include "hibr_test_libhibr.h"
#include "hibr_test_macros.h"
#include "hibr_test_memory.h"
#include "hibr_test_unused.h"

#include "../libhibr/libhibr_compressed_page_data.h"
#include "../libhibr/libhibr_compressed_page_map.h"
#include "../libhibr/libhibr_io_handle.h"

/* libhibr_file.c and libhibr_support.c are compiled for this test program
 * with the functions that are wrapped below renamed
 */

/* The functions of which the failure can be injected
 */
enum HIBR_TEST_FAILING_FUNCTIONS
{
	HIBR_TEST_FAIL_LIBBFIO_HANDLE_FREE = 1,
	HIBR_TEST_FAIL_LIBFCACHE_CACHE_FREE,
	HIBR_TEST_FAIL_LIBFDATA_LIST_FREE,
	HIBR_TEST_FAIL_LIBHIBR_COMPRESSED_PAGE_DATA_FREE,
	HIBR_TEST_FAIL_LIBHIBR_COMPRESSED_PAGE_MAP_FREE,
	HIBR_TEST_FAIL_LIBHIBR_IO_HANDLE_FREE,
	HIBR_TEST_FAIL_GET_ELEMENT_VALUE
};

/* Wraps libbfio_handle_free
 * The function is always called and the failure is injected into its result
 * Returns the result of libbfio_handle_free or -1 if the failure is injected
 */
int hibr_test_libbfio_handle_free(
     libbfio_handle_t **handle,
     libcerror_error_t **error )
{
	int result = 0;

	result = libbfio_handle_free(
	          handle,
	          error );

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_LIBBFIO_HANDLE_FREE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( result );
}

/* Wraps libfcache_cache_free
 * The function is always called and the failure is injected into its result
 * Returns the result of libfcache_cache_free or -1 if the failure is injected
 */
int hibr_test_libfcache_cache_free(
     libfcache_cache_t **cache,
     libcerror_error_t **error )
{
	int result = 0;

	result = libfcache_cache_free(
	          cache,
	          error );

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_LIBFCACHE_CACHE_FREE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( result );
}

/* Wraps libfdata_list_free
 * The function is always called and the failure is injected into its result
 * Returns the result of libfdata_list_free or -1 if the failure is injected
 */
int hibr_test_libfdata_list_free(
     libfdata_list_t **list,
     libcerror_error_t **error )
{
	int result = 0;

	result = libfdata_list_free(
	          list,
	          error );

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_LIBFDATA_LIST_FREE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( result );
}

/* Wraps libhibr_compressed_page_data_free
 * The function is always called and the failure is injected into its result
 * Returns the result of libhibr_compressed_page_data_free or -1 if the failure is injected
 */
int hibr_test_libhibr_compressed_page_data_free(
     libhibr_compressed_page_data_t **compressed_page_data,
     libcerror_error_t **error )
{
	int result = 0;

	result = libhibr_compressed_page_data_free(
	          compressed_page_data,
	          error );

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_LIBHIBR_COMPRESSED_PAGE_DATA_FREE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( result );
}

/* Wraps libhibr_compressed_page_map_free
 * The function is always called and the failure is injected into its result
 * Returns the result of libhibr_compressed_page_map_free or -1 if the failure is injected
 */
int hibr_test_libhibr_compressed_page_map_free(
     libhibr_compressed_page_map_t **compressed_page_map,
     libcerror_error_t **error )
{
	int result = 0;

	result = libhibr_compressed_page_map_free(
	          compressed_page_map,
	          error );

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_LIBHIBR_COMPRESSED_PAGE_MAP_FREE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( result );
}

/* Wraps libhibr_io_handle_free
 * The function is always called and the failure is injected into its result
 * Returns the result of libhibr_io_handle_free or -1 if the failure is injected
 */
int hibr_test_libhibr_io_handle_free(
     libhibr_io_handle_t **io_handle,
     libcerror_error_t **error )
{
	int result = 0;

	result = libhibr_io_handle_free(
	          io_handle,
	          error );

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_LIBHIBR_IO_HANDLE_FREE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( result );
}

/* Wraps libfdata_list_get_element_value_at_offset
 * If the failure is injected no element value is returned
 * Returns the result of libfdata_list_get_element_value_at_offset
 */
int hibr_test_libfdata_list_get_element_value_at_offset(
     libfdata_list_t *list,
     intptr_t *file_io_handle,
     libfdata_cache_t *cache,
     off64_t offset,
     int *element_index,
     off64_t *element_data_offset,
     intptr_t **element_value,
     uint8_t read_flags,
     libcerror_error_t **error )
{
	int result = 0;

	result = libfdata_list_get_element_value_at_offset(
	          list,
	          file_io_handle,
	          cache,
	          offset,
	          element_index,
	          element_data_offset,
	          element_value,
	          read_flags,
	          error );

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_GET_ELEMENT_VALUE,
	     NULL ) != 0 )
	{
		*element_value = NULL;
	}
	return( result );
}

/* Tests the libhibr_file_close and libhibr_file_free functions with internal functions failing
 * Returns 1 if successful or 0 if not
 */
int hibr_test_file_close_failures(
     void )
{
	int failing_functions[ 3 ] = {
		HIBR_TEST_FAIL_LIBBFIO_HANDLE_FREE,
		HIBR_TEST_FAIL_LIBFDATA_LIST_FREE,
		HIBR_TEST_FAIL_LIBFCACHE_CACHE_FREE };

	libcerror_error_t *error = NULL;
	libhibr_file_t *file     = NULL;
	int result               = 0;
	int test_number          = 0;

	result = hibr_test_write_file_fixture(
	          "hibr_test_file_internal.tmp",
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libhibr_file_close
	 */
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		result = libhibr_file_initialize(
		          &file,
		          &error );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libhibr_file_open(
		          file,
		          "hibr_test_file_internal.tmp",
		          LIBHIBR_OPEN_READ,
		          &error );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		hibr_test_failing_function = failing_functions[ test_number ];

		result = libhibr_file_close(
		          file,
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

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "hibr_test_failing_function",
		 hibr_test_failing_function,
		 HIBR_TEST_FAIL_NONE );

		result = libhibr_file_free(
		          &file,
		          &error );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test libhibr_file_free
	 */
	result = libhibr_file_initialize(
	          &file,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libhibr_file_open(
	          file,
	          "hibr_test_file_internal.tmp",
	          LIBHIBR_OPEN_READ,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	hibr_test_failing_function = HIBR_TEST_FAIL_LIBHIBR_IO_HANDLE_FREE;

	result = libhibr_file_free(
	          &file,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_failing_function",
	 hibr_test_failing_function,
	 HIBR_TEST_FAIL_NONE );

	return( 1 );

on_error:
	hibr_test_failing_function = HIBR_TEST_FAIL_NONE;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libhibr_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libhibr_file_open and libhibr_file_read_buffer functions with internal functions failing
 * Returns 1 if successful or 0 if not
 */
int hibr_test_file_open_and_read_failures(
     void )
{
	uint8_t buffer[ 16 ];

	int failing_functions[ 2 ] = {
		HIBR_TEST_FAIL_LIBHIBR_COMPRESSED_PAGE_MAP_FREE,
		HIBR_TEST_FAIL_LIBHIBR_COMPRESSED_PAGE_DATA_FREE };

	libcerror_error_t *error = NULL;
	libhibr_file_t *file     = NULL;
	ssize_t read_count       = 0;
	int result               = 0;
	int test_number          = 0;

	result = hibr_test_write_file_fixture(
	          "hibr_test_file_internal.tmp",
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libhibr_file_initialize(
	          &file,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libhibr_file_open
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		hibr_test_failing_function = failing_functions[ test_number ];

		result = libhibr_file_open(
		          file,
		          "hibr_test_file_internal.tmp",
		          LIBHIBR_OPEN_READ,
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

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "hibr_test_failing_function",
		 hibr_test_failing_function,
		 HIBR_TEST_FAIL_NONE );
	}
	/* Test libhibr_file_read_buffer
	 */
	result = libhibr_file_open(
	          file,
	          "hibr_test_file_internal.tmp",
	          LIBHIBR_OPEN_READ,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	hibr_test_failing_function = HIBR_TEST_FAIL_GET_ELEMENT_VALUE;

	read_count = libhibr_file_read_buffer(
	              file,
	              buffer,
	              16,
	              &error );

	HIBR_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_failing_function",
	 hibr_test_failing_function,
	 HIBR_TEST_FAIL_NONE );

	result = libhibr_file_free(
	          &file,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	hibr_test_failing_function = HIBR_TEST_FAIL_NONE;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libhibr_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libhibr_check_file_signature function with freeing the file IO handle failing
 * Returns 1 if successful or 0 if not
 */
int hibr_test_check_file_signature_free_failure(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = hibr_test_write_file_fixture(
	          "hibr_test_file_internal.tmp",
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	hibr_test_failing_function = HIBR_TEST_FAIL_LIBBFIO_HANDLE_FREE;

	result = libhibr_check_file_signature(
	          "hibr_test_file_internal.tmp",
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

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_failing_function",
	 hibr_test_failing_function,
	 HIBR_TEST_FAIL_NONE );
	return( 1 );

on_error:
	hibr_test_failing_function = HIBR_TEST_FAIL_NONE;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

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

	HIBR_TEST_RUN(
	 "libhibr_file_close_failures",
	 hibr_test_file_close_failures );

	HIBR_TEST_RUN(
	 "libhibr_file_open_and_read_failures",
	 hibr_test_file_open_and_read_failures );

	HIBR_TEST_RUN(
	 "libhibr_check_file_signature_free_failure",
	 hibr_test_check_file_signature_free_failure );

	remove(
	 "hibr_test_file_internal.tmp" );

	return( EXIT_SUCCESS );

on_error:
	remove(
	 "hibr_test_file_internal.tmp" );

	return( EXIT_FAILURE );
}
