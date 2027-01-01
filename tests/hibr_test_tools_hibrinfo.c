/*
 * Tools hibrinfo test program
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
#include "../hibrtools/info_handle.h"

/* hibrinfo.c is compiled for this test program with main and the functions
 * that are wrapped below renamed
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
#define hibr_test_hibrinfo_main		hibr_test_hibrinfo_wmain
#endif

int hibr_test_hibrinfo_main(
     int argc,
     system_character_t * const argv[] );

void hibrinfo_signal_handler(
      hibrtools_signal_t signal );

extern info_handle_t *hibrinfo_info_handle;
extern int hibrinfo_abort;

int hibr_test_closed_file_descriptor = -1;

/* The functions of which the failure can be injected
 */
enum HIBR_TEST_FAILING_FUNCTIONS
{
	HIBR_TEST_FAIL_LOCALE_INITIALIZE = 1,
	HIBR_TEST_FAIL_OUTPUT_INITIALIZE,
	HIBR_TEST_FAIL_GET_OPTIONS_STRING,
	HIBR_TEST_FAIL_INFO_HANDLE_INITIALIZE,
	HIBR_TEST_FAIL_INFO_HANDLE_OPEN_INPUT,
	HIBR_TEST_FAIL_INFO_HANDLE_FILE_FPRINT,
	HIBR_TEST_FAIL_INFO_HANDLE_CLOSE,
	HIBR_TEST_FAIL_INFO_HANDLE_FREE,
	HIBR_TEST_FAIL_INFO_HANDLE_SIGNAL_ABORT,
	HIBR_TEST_FAIL_CLOSE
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

/* Wraps info_handle_initialize
 * Returns the result of info_handle_initialize or -1 if the failure is injected
 */
int hibr_test_info_handle_initialize(
     info_handle_t **info_handle,
     libcerror_error_t **error )
{
	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_INFO_HANDLE_INITIALIZE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( info_handle_initialize(
	         info_handle,
	         error ) );
}

/* Wraps info_handle_open_input
 * Returns the result of info_handle_open_input or -1 if the failure is injected
 */
int hibr_test_info_handle_open_input(
     info_handle_t *info_handle,
     const system_character_t *filename,
     libcerror_error_t **error )
{
	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_INFO_HANDLE_OPEN_INPUT,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( info_handle_open_input(
	         info_handle,
	         filename,
	         error ) );
}

/* Wraps info_handle_file_fprint
 * Returns the result of info_handle_file_fprint or -1 if the failure is injected
 */
int hibr_test_info_handle_file_fprint(
     info_handle_t *info_handle,
     libcerror_error_t **error )
{
	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_INFO_HANDLE_FILE_FPRINT,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( info_handle_file_fprint(
	         info_handle,
	         error ) );
}

/* Wraps info_handle_close
 * Returns the result of info_handle_close or -1 if the failure is injected
 */
int hibr_test_info_handle_close(
     info_handle_t *info_handle,
     libcerror_error_t **error )
{
	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_INFO_HANDLE_CLOSE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( info_handle_close(
	         info_handle,
	         error ) );
}

/* Wraps info_handle_free
 * Returns the result of info_handle_free or -1 if the failure is injected
 */
int hibr_test_info_handle_free(
     info_handle_t **info_handle,
     libcerror_error_t **error )
{
	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_INFO_HANDLE_FREE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( info_handle_free(
	         info_handle,
	         error ) );
}

/* Wraps info_handle_signal_abort
 * Returns the result of info_handle_signal_abort or -1 if the failure is injected
 */
int hibr_test_info_handle_signal_abort(
     info_handle_t *info_handle,
     libcerror_error_t **error )
{
	if( hibr_test_inject_failure(
	     HIBR_TEST_FAIL_INFO_HANDLE_SIGNAL_ABORT,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( info_handle_signal_abort(
	         info_handle,
	         error ) );
}

/* Runs the hibrinfo main function and checks its exit status
 * The option and source are optional and can be NULL
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_hibrinfo_run_main(
     const system_character_t *option,
     const system_character_t *source,
     int failing_function,
     int expected_exit_status )
{
	system_character_t *argv[ 4 ] = { NULL, NULL, NULL, NULL };

	int argc                      = 0;
	int exit_status               = 0;

	argv[ argc++ ] = (system_character_t *) _SYSTEM_STRING( "hibrinfo" );

	if( option != NULL )
	{
		argv[ argc++ ] = (system_character_t *) option;
	}
	if( source != NULL )
	{
		argv[ argc++ ] = (system_character_t *) source;
	}
	/* Restart the parsing of the options
	 */
	optind = 1;

	hibr_test_failing_function = failing_function;

	exit_status = hibr_test_hibrinfo_main(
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

	HIBR_TEST_ASSERT_IS_NULL(
	 "hibrinfo_info_handle",
	 hibrinfo_info_handle );

	return( 1 );

on_error:
	hibr_test_failing_function = HIBR_TEST_FAIL_NONE;

	if( hibrinfo_info_handle != NULL )
	{
		info_handle_free(
		 &hibrinfo_info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the hibrinfo main function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_hibrinfo_main(
     void )
{
	int failing_functions[ 8 ] = {
		HIBR_TEST_FAIL_LOCALE_INITIALIZE,
		HIBR_TEST_FAIL_OUTPUT_INITIALIZE,
		HIBR_TEST_FAIL_GET_OPTIONS_STRING,
		HIBR_TEST_FAIL_INFO_HANDLE_INITIALIZE,
		HIBR_TEST_FAIL_INFO_HANDLE_OPEN_INPUT,
		HIBR_TEST_FAIL_INFO_HANDLE_FILE_FPRINT,
		HIBR_TEST_FAIL_INFO_HANDLE_CLOSE,
		HIBR_TEST_FAIL_INFO_HANDLE_FREE };

	libcerror_error_t *error = NULL;
	int result               = 0;
	int test_number          = 0;

	result = hibr_test_write_file_fixture(
	          "hibr_test_tools_hibrinfo.tmp",
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = hibr_test_tools_hibrinfo_run_main(
	          NULL,
	          _SYSTEM_STRING( "hibr_test_tools_hibrinfo.tmp" ),
	          HIBR_TEST_FAIL_NONE,
	          EXIT_SUCCESS );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = hibr_test_tools_hibrinfo_run_main(
	          _SYSTEM_STRING( "-v" ),
	          _SYSTEM_STRING( "hibr_test_tools_hibrinfo.tmp" ),
	          HIBR_TEST_FAIL_NONE,
	          EXIT_SUCCESS );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = hibr_test_tools_hibrinfo_run_main(
	          _SYSTEM_STRING( "-h" ),
	          NULL,
	          HIBR_TEST_FAIL_NONE,
	          EXIT_SUCCESS );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = hibr_test_tools_hibrinfo_run_main(
	          _SYSTEM_STRING( "-V" ),
	          NULL,
	          HIBR_TEST_FAIL_NONE,
	          EXIT_SUCCESS );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = hibr_test_tools_hibrinfo_run_main(
	          _SYSTEM_STRING( "-Z" ),
	          NULL,
	          HIBR_TEST_FAIL_NONE,
	          EXIT_FAILURE );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = hibr_test_tools_hibrinfo_run_main(
	          NULL,
	          NULL,
	          HIBR_TEST_FAIL_NONE,
	          EXIT_FAILURE );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = hibr_test_tools_hibrinfo_run_main(
	          NULL,
	          _SYSTEM_STRING( "hibr_test_tools_hibrinfo_missing.tmp" ),
	          HIBR_TEST_FAIL_NONE,
	          EXIT_FAILURE );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with the functions used by main failing
	 */
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		result = hibr_test_tools_hibrinfo_run_main(
		          NULL,
		          _SYSTEM_STRING( "hibr_test_tools_hibrinfo.tmp" ),
		          failing_functions[ test_number ],
		          EXIT_FAILURE );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* On Windows the signal handler uses _close, which is not replaced
 */
#if !defined( WINAPI ) || defined( __CYGWIN__ )

/* Tests the hibrinfo_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_hibrinfo_signal_handler(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test without an info handle
	 */
	hibrinfo_abort                   = 0;
	hibr_test_closed_file_descriptor = -1;

	hibrinfo_signal_handler(
	 (hibrtools_signal_t) 0 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibrinfo_abort",
	 hibrinfo_abort,
	 1 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_closed_file_descriptor",
	 hibr_test_closed_file_descriptor,
	 0 );

	result = info_handle_initialize(
	          &hibrinfo_info_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with an info handle
	 */
	hibrinfo_abort = 0;

	hibrinfo_signal_handler(
	 (hibrtools_signal_t) 0 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibrinfo_abort",
	 hibrinfo_abort,
	 1 );

	/* Test with the info handle and stdin failing
	 */
	hibr_test_failing_function = HIBR_TEST_FAIL_INFO_HANDLE_SIGNAL_ABORT;

	hibrinfo_signal_handler(
	 (hibrtools_signal_t) 0 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_failing_function",
	 hibr_test_failing_function,
	 HIBR_TEST_FAIL_NONE );

	hibr_test_failing_function = HIBR_TEST_FAIL_CLOSE;

	hibrinfo_signal_handler(
	 (hibrtools_signal_t) 0 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "hibr_test_failing_function",
	 hibr_test_failing_function,
	 HIBR_TEST_FAIL_NONE );

	result = info_handle_free(
	          &hibrinfo_info_handle,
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
	if( hibrinfo_info_handle != NULL )
	{
		info_handle_free(
		 &hibrinfo_info_handle,
		 NULL );
	}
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
	 "hibrinfo_main",
	 hibr_test_tools_hibrinfo_main );

#if !defined( WINAPI ) || defined( __CYGWIN__ )

	HIBR_TEST_RUN(
	 "hibrinfo_signal_handler",
	 hibr_test_tools_hibrinfo_signal_handler );

#endif /* !defined( WINAPI ) || defined( __CYGWIN__ ) */

	remove(
	 "hibr_test_tools_hibrinfo.tmp" );

	return( EXIT_SUCCESS );

on_error:
	remove(
	 "hibr_test_tools_hibrinfo.tmp" );

	return( EXIT_FAILURE );
}
