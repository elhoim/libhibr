/*
 * Tools hibrmount test program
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

#include <stdio.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "hibr_test_functions.h"
#include "hibr_test_libcerror.h"
#include "hibr_test_libhibr.h"
#include "hibr_test_macros.h"
#include "hibr_test_memory.h"
#include "hibr_test_unused.h"

#include "../hibrtools/hibrtools_getopt.h"
#include "../hibrtools/hibrtools_libclocale.h"
#include "../hibrtools/hibrtools_output.h"
#include "../hibrtools/hibrtools_signal.h"
#include "../hibrtools/mount_fuse.h"
#include "../hibrtools/mount_handle.h"

/* hibrmount.c is compiled for this test program with main, the functions
 * that are wrapped below and the FUSE functions renamed
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
#define hibr_test_hibrmount_main	hibr_test_hibrmount_wmain
#endif

/* The FUSE functions cannot be replaced on Cygwin, where they are defined in the FUSE headers
 */
#if ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) ) && !defined( __CYGWIN__ )
#define HAVE_HIBR_TEST_FUSE	1
#endif

int hibr_test_hibrmount_main(
     int argc,
     system_character_t * const argv[] );

void hibrmount_signal_handler(
      hibrtools_signal_t signal );

extern mount_handle_t *hibrmount_mount_handle;
extern int hibrmount_abort;

int hibr_test_closed_file_descriptor = -1;

/* The functions of which the failure can be injected
 */
enum HIBR_TEST_FAILING_FUNCTIONS
{
	HIBR_TEST_FAIL_LOCALE_INITIALIZE = 1,
	HIBR_TEST_FAIL_OUTPUT_INITIALIZE,
	HIBR_TEST_FAIL_GET_OPTIONS_STRING,
	HIBR_TEST_FAIL_MOUNT_HANDLE_INITIALIZE,
	HIBR_TEST_FAIL_MOUNT_HANDLE_SET_PATH_PREFIX,
	HIBR_TEST_FAIL_MOUNT_HANDLE_OPEN,
	HIBR_TEST_FAIL_MOUNT_HANDLE_SIGNAL_ABORT,
	HIBR_TEST_FAIL_CLOSE,
	HIBR_TEST_FAIL_MEMORY_SET,
	HIBR_TEST_FAIL_FUSE_OPT_ADD_ARG_1,
	HIBR_TEST_FAIL_FUSE_OPT_ADD_ARG_2,
	HIBR_TEST_FAIL_FUSE_OPT_ADD_ARG_3,
	HIBR_TEST_FAIL_FUSE_NEW,
	HIBR_TEST_FAIL_FUSE_MOUNT,
	HIBR_TEST_FAIL_FUSE_DAEMONIZE,
	HIBR_TEST_FAIL_FUSE_LOOP
};

/* Replaces close, so that the signal handler does not close stdin of the test program
 * Returns 0 if successful or -1 on error
 */
int hibr_test_close(
     int file_descriptor )
{
	hibr_test_closed_file_descriptor = file_descriptor;

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_CLOSE,
	     NULL ) != 0 )
	{
		return( -1 );
	}
	return( 0 );
}

/* Wraps libclocale_initialize
 * Returns the result of libclocale_initialize or -1 if the failure is injected
 */
int hibr_test_libclocale_initialize(
     const char *domain_name,
     libcerror_error_t **error )
{
	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_LOCALE_INITIALIZE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( libclocale_initialize(
	         domain_name,
	         error ) );
}

/* Wraps hibrtools_output_initialize
 * Returns the result of hibrtools_output_initialize or -1 if the failure is injected
 */
int hibr_test_hibrtools_output_initialize(
     int stdio_mode,
     libcerror_error_t **error )
{
	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_OUTPUT_INITIALIZE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( hibrtools_output_initialize(
	         stdio_mode,
	         error ) );
}

/* Wraps hibrtools_getopt_get_options_string
 * Returns the result of hibrtools_getopt_get_options_string or -1 if the failure is injected
 */
int hibr_test_hibrtools_getopt_get_options_string(
     const hibrtools_option_t *options,
     int number_of_options,
     system_character_t *options_string,
     size_t options_string_size )
{
	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_GET_OPTIONS_STRING,
	     NULL ) != 0 )
	{
		return( -1 );
	}
	return( hibrtools_getopt_get_options_string(
	         options,
	         number_of_options,
	         options_string,
	         options_string_size ) );
}

/* Wraps mount_handle_initialize
 * Returns the result of mount_handle_initialize or -1 if the failure is injected
 */
int hibr_test_mount_handle_initialize(
     mount_handle_t **mount_handle,
     libcerror_error_t **error )
{
	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_MOUNT_HANDLE_INITIALIZE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( mount_handle_initialize(
	         mount_handle,
	         error ) );
}

/* Wraps mount_handle_set_path_prefix
 * Returns the result of mount_handle_set_path_prefix or -1 if the failure is injected
 */
int hibr_test_mount_handle_set_path_prefix(
     mount_handle_t *mount_handle,
     const system_character_t *path_prefix,
     size_t path_prefix_size,
     libcerror_error_t **error )
{
	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_MOUNT_HANDLE_SET_PATH_PREFIX,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( mount_handle_set_path_prefix(
	         mount_handle,
	         path_prefix,
	         path_prefix_size,
	         error ) );
}

/* Wraps mount_handle_signal_abort
 * Returns the result of mount_handle_signal_abort or -1 if the failure is injected
 */
int hibr_test_mount_handle_signal_abort(
     mount_handle_t *mount_handle,
     libcerror_error_t **error )
{
	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_MOUNT_HANDLE_SIGNAL_ABORT,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( mount_handle_signal_abort(
	         mount_handle,
	         error ) );
}

/* Wraps mount_handle_open
 * Returns the result of mount_handle_open or -1 if the failure is injected
 */
int hibr_test_mount_handle_open(
     mount_handle_t *mount_handle,
     const system_character_t *filename,
     libcerror_error_t **error )
{
	int result = 0;

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_MOUNT_HANDLE_OPEN,
	     error ) != 0 )
	{
		return( -1 );
	}
	result = mount_handle_open(
	          mount_handle,
	          filename,
	          error );

#if defined( HAVE_HIBR_TEST_MEMORY )
	/* The next memset is that of main, which follows opening the mount handle
	 */
	if( hibr_test_failing_function == HIBR_TEST_FAIL_MEMORY_SET )
	{
		hibr_test_failing_function            = HIBR_TEST_FAIL_NONE;
		hibr_test_memset_attempts_before_fail = 0;
	}
#endif
	return( result );
}

/* Wraps mount_handle_free
 * The mount handle is closed first, since main frees it after a failure without closing it
 * Returns the result of mount_handle_free
 */
int hibr_test_mount_handle_free(
     mount_handle_t **mount_handle,
     libcerror_error_t **error )
{
	if( ( mount_handle != NULL )
	 && ( *mount_handle != NULL ) )
	{
		mount_handle_close(
		 *mount_handle,
		 NULL );
	}
	return( mount_handle_free(
	         mount_handle,
	         error ) );
}

#if defined( HAVE_HIBR_TEST_FUSE )

/* The values passed to the replacements of the FUSE functions
 */
int hibr_test_fuse_number_of_arguments   = 0;
char hibr_test_fuse_arguments[ 3 ][ 32 ];
char hibr_test_fuse_mount_point[ 32 ];
int hibr_test_fuse_operations_are_set    = 0;
void *hibr_test_fuse_private_data        = NULL;
int hibr_test_fuse_foreground            = 0;
int hibr_test_fuse_daemonize_count       = 0;
int hibr_test_fuse_loop_count            = 0;
int hibr_test_fuse_unmount_count         = 0;
int hibr_test_fuse_destroy_count         = 0;
int hibr_test_fuse_handle_data           = 0;

/* Replaces fuse_opt_add_arg
 * Returns 0 if successful or -1 on error
 */
int hibr_test_fuse_opt_add_arg(
     struct fuse_args *arguments HIBR_TEST_ATTRIBUTE_UNUSED,
     const char *argument )
{
	size_t argument_length = 0;

	HIBR_TEST_UNREFERENCED_PARAMETER( arguments )

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_FUSE_OPT_ADD_ARG_1 + hibr_test_fuse_number_of_arguments,
	     NULL ) != 0 )
	{
		return( -1 );
	}
	argument_length = narrow_string_length(
	                   argument );

	if( ( hibr_test_fuse_number_of_arguments >= 3 )
	 || ( argument_length >= 32 ) )
	{
		return( -1 );
	}
	if( memory_copy(
	     hibr_test_fuse_arguments[ hibr_test_fuse_number_of_arguments ],
	     argument,
	     argument_length + 1 ) == NULL )
	{
		return( -1 );
	}
	hibr_test_fuse_number_of_arguments++;

	return( 0 );
}

/* Replaces fuse_opt_free_args
 */
void hibr_test_fuse_opt_free_args(
      struct fuse_args *arguments HIBR_TEST_ATTRIBUTE_UNUSED )
{
	HIBR_TEST_UNREFERENCED_PARAMETER( arguments )
}

/* Creates a FUSE handle and keeps the values passed to fuse_new
 * Returns a handle if successful or NULL on error
 */
struct fuse *hibr_test_fuse_create_handle(
              const struct fuse_operations *operations,
              void *private_data )
{
	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_FUSE_NEW,
	     NULL ) != 0 )
	{
		return( NULL );
	}
	hibr_test_fuse_operations_are_set = (int) ( ( operations->open == &mount_fuse_open )
	                                         && ( operations->read == &mount_fuse_read )
	                                         && ( operations->release == &mount_fuse_release )
	                                         && ( operations->opendir == &mount_fuse_opendir )
	                                         && ( operations->readdir == &mount_fuse_readdir )
	                                         && ( operations->releasedir == &mount_fuse_releasedir )
	                                         && ( operations->getattr == &mount_fuse_getattr )
	                                         && ( operations->destroy == &mount_fuse_destroy ) );

	hibr_test_fuse_private_data = private_data;

	return( (struct fuse *) &hibr_test_fuse_handle_data );
}

/* Keeps the mount point passed to fuse_mount
 * Returns 0 if successful or -1 on error
 */
int hibr_test_fuse_set_mount_point(
     const char *mount_point )
{
	size_t mount_point_length = 0;

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_FUSE_MOUNT,
	     NULL ) != 0 )
	{
		return( -1 );
	}
	mount_point_length = narrow_string_length(
	                      mount_point );

	if( mount_point_length >= 32 )
	{
		return( -1 );
	}
	if( memory_copy(
	     hibr_test_fuse_mount_point,
	     mount_point,
	     mount_point_length + 1 ) == NULL )
	{
		return( -1 );
	}
	return( 0 );
}

#if defined( HAVE_LIBFUSE3 )

/* Replaces fuse_new
 * Returns a handle if successful or NULL on error
 */
struct fuse *hibr_test_fuse_new(
              struct fuse_args *arguments HIBR_TEST_ATTRIBUTE_UNUSED,
              const struct fuse_operations *operations,
              size_t operations_size HIBR_TEST_ATTRIBUTE_UNUSED,
              void *private_data )
{
	HIBR_TEST_UNREFERENCED_PARAMETER( arguments )
	HIBR_TEST_UNREFERENCED_PARAMETER( operations_size )

	return( hibr_test_fuse_create_handle(
	         operations,
	         private_data ) );
}

/* Replaces the function that fuse_new calls as of FUSE 3.17
 * Returns a handle if successful or NULL on error
 */
struct fuse *hibr_test_fuse_new_with_version(
              struct fuse_args *arguments HIBR_TEST_ATTRIBUTE_UNUSED,
              const struct fuse_operations *operations,
              size_t operations_size HIBR_TEST_ATTRIBUTE_UNUSED,
              void *version HIBR_TEST_ATTRIBUTE_UNUSED,
              void *private_data )
{
	HIBR_TEST_UNREFERENCED_PARAMETER( arguments )
	HIBR_TEST_UNREFERENCED_PARAMETER( operations_size )
	HIBR_TEST_UNREFERENCED_PARAMETER( version )

	return( hibr_test_fuse_create_handle(
	         operations,
	         private_data ) );
}

/* Replaces fuse_mount
 * Returns 0 if successful or -1 on error
 */
int hibr_test_fuse_mount(
     struct fuse *fuse_handle HIBR_TEST_ATTRIBUTE_UNUSED,
     const char *mount_point )
{
	HIBR_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	return( hibr_test_fuse_set_mount_point(
	         mount_point ) );
}

/* Replaces fuse_unmount
 */
void hibr_test_fuse_unmount(
      struct fuse *fuse_handle HIBR_TEST_ATTRIBUTE_UNUSED )
{
	HIBR_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	hibr_test_fuse_unmount_count++;
}

#else

/* Replaces fuse_new of FUSE 2, which is not renamed since in FUSE 3 it is a macro
 * Returns a handle if successful or NULL on error
 */
struct fuse *fuse_new(
              struct fuse_chan *fuse_channel HIBR_TEST_ATTRIBUTE_UNUSED,
              struct fuse_args *arguments HIBR_TEST_ATTRIBUTE_UNUSED,
              const struct fuse_operations *operations,
              size_t operations_size HIBR_TEST_ATTRIBUTE_UNUSED,
              void *private_data )
{
	HIBR_TEST_UNREFERENCED_PARAMETER( fuse_channel )
	HIBR_TEST_UNREFERENCED_PARAMETER( arguments )
	HIBR_TEST_UNREFERENCED_PARAMETER( operations_size )

	return( hibr_test_fuse_create_handle(
	         operations,
	         private_data ) );
}

/* Replaces fuse_mount of FUSE 2
 * Returns a channel if successful or NULL on error
 */
struct fuse_chan *hibr_test_fuse_mount(
                   const char *mount_point,
                   struct fuse_args *arguments HIBR_TEST_ATTRIBUTE_UNUSED )
{
	HIBR_TEST_UNREFERENCED_PARAMETER( arguments )

	if( hibr_test_fuse_set_mount_point(
	     mount_point ) != 0 )
	{
		return( NULL );
	}
	return( (struct fuse_chan *) &hibr_test_fuse_handle_data );
}

/* Replaces fuse_unmount of FUSE 2
 */
void hibr_test_fuse_unmount(
      const char *mount_point HIBR_TEST_ATTRIBUTE_UNUSED,
      struct fuse_chan *fuse_channel HIBR_TEST_ATTRIBUTE_UNUSED )
{
	HIBR_TEST_UNREFERENCED_PARAMETER( mount_point )
	HIBR_TEST_UNREFERENCED_PARAMETER( fuse_channel )

	hibr_test_fuse_unmount_count++;
}

#endif /* defined( HAVE_LIBFUSE3 ) */

/* Replaces fuse_daemonize
 * Returns 0 if successful or -1 on error
 */
int hibr_test_fuse_daemonize(
     int foreground )
{
	hibr_test_fuse_foreground = foreground;

	hibr_test_fuse_daemonize_count++;

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_FUSE_DAEMONIZE,
	     NULL ) != 0 )
	{
		return( -1 );
	}
	return( 0 );
}

/* Replaces fuse_loop
 * Returns 0 if successful or -1 on error
 */
int hibr_test_fuse_loop(
     struct fuse *fuse_handle HIBR_TEST_ATTRIBUTE_UNUSED )
{
	HIBR_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	hibr_test_fuse_loop_count++;

	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_FUSE_LOOP,
	     NULL ) != 0 )
	{
		return( -1 );
	}
	return( 0 );
}

/* Replaces fuse_destroy
 */
void hibr_test_fuse_destroy(
      struct fuse *fuse_handle HIBR_TEST_ATTRIBUTE_UNUSED )
{
	HIBR_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	hibr_test_fuse_destroy_count++;
}

/* Clears the values passed to the replacements of the FUSE functions
 */
void hibr_test_fuse_reset(
      void )
{
	hibr_test_fuse_number_of_arguments = 0;
	hibr_test_fuse_mount_point[ 0 ]    = 0;
	hibr_test_fuse_foreground          = -1;
	hibr_test_fuse_operations_are_set  = 0;
	hibr_test_fuse_private_data        = NULL;
	hibr_test_fuse_daemonize_count     = 0;
	hibr_test_fuse_loop_count          = 0;
	hibr_test_fuse_unmount_count       = 0;
	hibr_test_fuse_destroy_count       = 0;
}

#endif /* defined( HAVE_HIBR_TEST_FUSE ) */

/* Closes and frees the mount handle, which main leaves to mount_fuse_destroy
 */
void hibr_test_free_mount_handle(
      void )
{
	if( hibrmount_mount_handle != NULL )
	{
		mount_handle_close(
		 hibrmount_mount_handle,
		 NULL );
		mount_handle_free(
		 &hibrmount_mount_handle,
		 NULL );
	}
}

/* Runs the hibrmount main function and checks its exit status
 * The option, extended options, source and mount point are optional and can be NULL
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_hibrmount_run_main(
     const system_character_t *option,
     const system_character_t *extended_options,
     const system_character_t *source,
     const system_character_t *mount_point,
     int failing_function,
     int expected_exit_status )
{
	system_character_t *argv[ 7 ] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL };

	int argc                      = 0;
	int exit_status               = 0;

	argv[ argc++ ] = (system_character_t *) _SYSTEM_STRING( "hibrmount" );

	if( option != NULL )
	{
		argv[ argc++ ] = (system_character_t *) option;
	}
	if( extended_options != NULL )
	{
		argv[ argc++ ] = (system_character_t *) _SYSTEM_STRING( "-X" );
		argv[ argc++ ] = (system_character_t *) extended_options;
	}
	if( source != NULL )
	{
		argv[ argc++ ] = (system_character_t *) source;
	}
	if( mount_point != NULL )
	{
		argv[ argc++ ] = (system_character_t *) mount_point;
	}
	/* Restart the parsing of the options
	 */
	optind = 1;

	hibr_test_failing_function = failing_function;

	exit_status = hibr_test_hibrmount_main(
	               argc,
	               argv );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "exit_status",
	 exit_status,
	 expected_exit_status );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_failing_function",
	 hibr_test_failing_function,
	 HIBR_TEST_FAIL_NONE );

	return( 1 );

on_error:
	hibr_test_failing_function = HIBR_TEST_FAIL_NONE;

	hibr_test_free_mount_handle();

	return( 0 );
}

/* Tests the hibrmount main function up to mounting the file system
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_hibrmount_main(
     void )
{
	int failing_functions[ 6 ] = {
		HIBR_TEST_FAIL_LOCALE_INITIALIZE,
		HIBR_TEST_FAIL_OUTPUT_INITIALIZE,
		HIBR_TEST_FAIL_GET_OPTIONS_STRING,
		HIBR_TEST_FAIL_MOUNT_HANDLE_INITIALIZE,
		HIBR_TEST_FAIL_MOUNT_HANDLE_SET_PATH_PREFIX,
		HIBR_TEST_FAIL_MOUNT_HANDLE_OPEN };

	libcerror_error_t *error = NULL;
	int result               = 0;
	int test_number          = 0;

	result = hibr_test_write_file_fixture(
	          "hibr_test_tools_hibrmount.tmp",
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = hibr_test_tools_hibrmount_run_main(
	          _SYSTEM_STRING( "-h" ),
	          NULL,
	          NULL,
	          NULL,
	          HIBR_TEST_FAIL_NONE,
	          EXIT_SUCCESS );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = hibr_test_tools_hibrmount_run_main(
	          _SYSTEM_STRING( "-V" ),
	          NULL,
	          NULL,
	          NULL,
	          HIBR_TEST_FAIL_NONE,
	          EXIT_SUCCESS );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = hibr_test_tools_hibrmount_run_main(
	          _SYSTEM_STRING( "-Z" ),
	          NULL,
	          NULL,
	          NULL,
	          HIBR_TEST_FAIL_NONE,
	          EXIT_FAILURE );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = hibr_test_tools_hibrmount_run_main(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          HIBR_TEST_FAIL_NONE,
	          EXIT_FAILURE );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = hibr_test_tools_hibrmount_run_main(
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "hibr_test_tools_hibrmount.tmp" ),
	          NULL,
	          HIBR_TEST_FAIL_NONE,
	          EXIT_FAILURE );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = hibr_test_tools_hibrmount_run_main(
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "hibr_test_tools_hibrmount_missing.tmp" ),
	          _SYSTEM_STRING( "mount_point" ),
	          HIBR_TEST_FAIL_NONE,
	          EXIT_FAILURE );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "hibrmount_mount_handle",
	 hibrmount_mount_handle );

	/* Test with the functions used by main failing
	 */
	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		result = hibr_test_tools_hibrmount_run_main(
		          NULL,
		          NULL,
		          _SYSTEM_STRING( "hibr_test_tools_hibrmount.tmp" ),
		          _SYSTEM_STRING( "mount_point" ),
		          failing_functions[ test_number ],
		          EXIT_FAILURE );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		HIBR_TEST_ASSERT_IS_NULL(
		 "hibrmount_mount_handle",
		 hibrmount_mount_handle );
	}
#if !defined( HAVE_LIBFUSE ) && !defined( HAVE_LIBFUSE3 ) && !defined( HAVE_LIBOSXFUSE ) && !defined( HAVE_LIBDOKAN )
	/* Test without a sub system to mount the file system
	 */
	result = hibr_test_tools_hibrmount_run_main(
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "hibr_test_tools_hibrmount.tmp" ),
	          _SYSTEM_STRING( "mount_point" ),
	          HIBR_TEST_FAIL_NONE,
	          EXIT_FAILURE );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	hibr_test_free_mount_handle();

#endif
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	hibr_test_free_mount_handle();

	return( 0 );
}

#if defined( HAVE_HIBR_TEST_FUSE )

/* Tests mounting the file system in the hibrmount main function, with the FUSE functions replaced
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_hibrmount_mount(
     void )
{
	/* The functions of which the failure makes main fail and
	 * the number of times the FUSE handle is destroyed
	 */
	int failing_functions[ 7 ][ 2 ] = {
		{ HIBR_TEST_FAIL_FUSE_OPT_ADD_ARG_1, 0 },
		{ HIBR_TEST_FAIL_FUSE_OPT_ADD_ARG_2, 0 },
		{ HIBR_TEST_FAIL_FUSE_OPT_ADD_ARG_3, 0 },
		{ HIBR_TEST_FAIL_FUSE_NEW, 0 },
#if defined( HAVE_LIBFUSE3 )
		{ HIBR_TEST_FAIL_FUSE_MOUNT, 1 },
#else
		/* FUSE 2 mounts before it creates the FUSE handle
		 */
		{ HIBR_TEST_FAIL_FUSE_MOUNT, 0 },
#endif
		{ HIBR_TEST_FAIL_FUSE_DAEMONIZE, 1 },
		{ HIBR_TEST_FAIL_FUSE_LOOP, 1 } };

#if defined( HAVE_HIBR_TEST_MEMORY )
	system_character_t *argv[ 4 ] = {
		(system_character_t *) _SYSTEM_STRING( "hibrmount" ),
		(system_character_t *) _SYSTEM_STRING( "hibr_test_tools_hibrmount.tmp" ),
		(system_character_t *) _SYSTEM_STRING( "mount_point" ),
		NULL };
#endif

	libcerror_error_t *error = NULL;
	int result               = 0;
	int test_number          = 0;

	result = hibr_test_write_file_fixture(
	          "hibr_test_tools_hibrmount.tmp",
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases, without -v the process is daemonized
	 */
	hibr_test_fuse_reset();

	result = hibr_test_tools_hibrmount_run_main(
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "hibr_test_tools_hibrmount.tmp" ),
	          _SYSTEM_STRING( "mount_point" ),
	          HIBR_TEST_FAIL_NONE,
	          EXIT_SUCCESS );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_fuse_operations_are_set",
	 hibr_test_fuse_operations_are_set,
	 1 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_fuse_number_of_arguments",
	 hibr_test_fuse_number_of_arguments,
	 0 );

	result = narrow_string_compare(
	          hibr_test_fuse_mount_point,
	          "mount_point",
	          12 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_fuse_foreground",
	 hibr_test_fuse_foreground,
	 0 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_fuse_daemonize_count",
	 hibr_test_fuse_daemonize_count,
	 1 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_fuse_loop_count",
	 hibr_test_fuse_loop_count,
	 1 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_fuse_unmount_count",
	 hibr_test_fuse_unmount_count,
	 1 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_fuse_destroy_count",
	 hibr_test_fuse_destroy_count,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "hibrmount_mount_handle",
	 hibrmount_mount_handle );

	HIBR_TEST_ASSERT_EQUAL_INTPTR(
	 "hibr_test_fuse_private_data",
	 (intptr_t) hibr_test_fuse_private_data,
	 (intptr_t) hibrmount_mount_handle );

	hibr_test_free_mount_handle();

	/* Test with -v and extended options
	 */
	hibr_test_fuse_reset();

	result = hibr_test_tools_hibrmount_run_main(
	          _SYSTEM_STRING( "-v" ),
	          _SYSTEM_STRING( "allow_root" ),
	          _SYSTEM_STRING( "hibr_test_tools_hibrmount.tmp" ),
	          _SYSTEM_STRING( "mount_point" ),
	          HIBR_TEST_FAIL_NONE,
	          EXIT_SUCCESS );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_fuse_number_of_arguments",
	 hibr_test_fuse_number_of_arguments,
	 3 );

	result = narrow_string_compare(
	          hibr_test_fuse_arguments[ 0 ],
	          "",
	          1 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          hibr_test_fuse_arguments[ 1 ],
	          "-o",
	          3 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          hibr_test_fuse_arguments[ 2 ],
	          "allow_root",
	          11 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_fuse_daemonize_count",
	 hibr_test_fuse_daemonize_count,
	 0 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_fuse_loop_count",
	 hibr_test_fuse_loop_count,
	 1 );

	hibr_test_free_mount_handle();

	/* Test error cases
	 */
	for( test_number = 0;
	     test_number < 7;
	     test_number++ )
	{
		hibr_test_fuse_reset();

		result = hibr_test_tools_hibrmount_run_main(
		          NULL,
		          _SYSTEM_STRING( "allow_root" ),
		          _SYSTEM_STRING( "hibr_test_tools_hibrmount.tmp" ),
		          _SYSTEM_STRING( "mount_point" ),
		          failing_functions[ test_number ][ 0 ],
		          EXIT_FAILURE );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		HIBR_TEST_ASSERT_IS_NULL(
		 "hibrmount_mount_handle",
		 hibrmount_mount_handle );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "hibr_test_fuse_destroy_count",
		 hibr_test_fuse_destroy_count,
		 failing_functions[ test_number ][ 1 ] );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "hibr_test_fuse_unmount_count",
		 hibr_test_fuse_unmount_count,
		 0 );
	}
#if defined( HAVE_HIBR_TEST_MEMORY )
	/* Test with clearing the FUSE operations failing
	 * The exit status is only known if the compiler uses memset
	 */
	hibr_test_fuse_reset();

	hibr_test_failing_function = HIBR_TEST_FAIL_MEMORY_SET;

	optind = 1;

	result = hibr_test_hibrmount_main(
	          3,
	          argv );

	if( hibr_test_memset_attempts_before_fail != -1 )
	{
		hibr_test_memset_attempts_before_fail = -1;
	}
	else
	{
		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "hibr_test_failing_function",
		 hibr_test_failing_function,
		 HIBR_TEST_FAIL_NONE );

		HIBR_TEST_ASSERT_IS_NULL(
		 "hibrmount_mount_handle",
		 hibrmount_mount_handle );
	}
	hibr_test_free_mount_handle();

#endif /* defined( HAVE_HIBR_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	hibr_test_free_mount_handle();

	return( 0 );
}

#endif /* defined( HAVE_HIBR_TEST_FUSE ) */

/* On Windows the signal handler uses _close, which is not replaced
 */
#if !defined( WINAPI ) || defined( __CYGWIN__ )

/* Tests the hibrmount_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_hibrmount_signal_handler(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test without a mount handle
	 */
	hibrmount_abort                  = 0;
	hibr_test_closed_file_descriptor = -1;

	hibrmount_signal_handler(
	 (hibrtools_signal_t) 0 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibrmount_abort",
	 hibrmount_abort,
	 1 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_closed_file_descriptor",
	 hibr_test_closed_file_descriptor,
	 0 );

	result = mount_handle_initialize(
	          &hibrmount_mount_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with a mount handle
	 */
	hibrmount_abort = 0;

	hibrmount_signal_handler(
	 (hibrtools_signal_t) 0 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibrmount_abort",
	 hibrmount_abort,
	 1 );

	/* Test with the mount handle and stdin failing
	 */
	hibr_test_failing_function = HIBR_TEST_FAIL_MOUNT_HANDLE_SIGNAL_ABORT;

	hibrmount_signal_handler(
	 (hibrtools_signal_t) 0 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_failing_function",
	 hibr_test_failing_function,
	 HIBR_TEST_FAIL_NONE );

	hibr_test_failing_function = HIBR_TEST_FAIL_CLOSE;

	hibrmount_signal_handler(
	 (hibrtools_signal_t) 0 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_failing_function",
	 hibr_test_failing_function,
	 HIBR_TEST_FAIL_NONE );

	result = mount_handle_free(
	          &hibrmount_mount_handle,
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
	hibr_test_free_mount_handle();

	return( 0 );
}

#endif /* !defined( WINAPI ) || defined( __CYGWIN__ ) */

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
	 "hibrmount_main",
	 hibr_test_tools_hibrmount_main );

#if defined( HAVE_HIBR_TEST_FUSE )

	HIBR_TEST_RUN(
	 "hibrmount_mount",
	 hibr_test_tools_hibrmount_mount );

#endif /* defined( HAVE_HIBR_TEST_FUSE ) */

#if !defined( WINAPI ) || defined( __CYGWIN__ )

	HIBR_TEST_RUN(
	 "hibrmount_signal_handler",
	 hibr_test_tools_hibrmount_signal_handler );

#endif /* !defined( WINAPI ) || defined( __CYGWIN__ ) */

	remove(
	 "hibr_test_tools_hibrmount.tmp" );

	return( EXIT_SUCCESS );

on_error:
	remove(
	 "hibr_test_tools_hibrmount.tmp" );

	return( EXIT_FAILURE );
}
