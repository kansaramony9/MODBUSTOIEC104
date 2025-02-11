#!/usr/bin/perl
# No 'use strict' and no 'use CGI'
# use DBI;
use warnings;
# Include the external file containing the function
# Define constants if not already defined
# eval 'sub IPC_CREAT {0001000}' unless defined &IPC_CREAT;
# eval 'sub IPC_RMID {0}'        unless defined &IPC_RMID;
# # Other constants for shared memory
# eval 'sub SHM_RDONLY {0x100}' unless defined &SHM_RDONLY;
# eval 'sub SHM_RND {0x200}' unless defined &SHM_RND;

# Enable exception handling by wrapping the entire script in eval
eval {

    require "commonFunctions.pl";  # This will load commonFunctions.pl




   

    # Check if the request is a GET request
    if ($ENV{'REQUEST_METHOD'} ne 'GET') {
        print "HTTP/1.1 500 Internal Server Error\n";
        print "Content-Type: application/json\n\n";  # HTTP header
        print '{"status": "error", "message": "This script only accepts GET requests."}';
        # print "<html><body><h1>Error: This script only accepts GET requests.</h1></body></html>";
        exit;
    }

    # Get parameters from the URL (GET request)
    my $rowid = $ENV{'QUERY_STRING'} =~ /rowid=([^&]*)/ ? $1 : '';
    # my $p0 = $ENV{'QUERY_STRING'} =~ /p0=([^&]*)/ ? $1 : '';
    # my $p1 = $ENV{'QUERY_STRING'} =~ /p1=([^&]*)/ ? $1 : '';

    # Validate if 'rowid' is an integer
    if ($rowid =~ /^\d+$/) {
        # 'rowid' is a valid integer
    } else {
        print "HTTP/1.1 500 Internal Server Error\n";
        print "Content-Type: application/json\n\n";  # HTTP header
        print '{"status": "error", "message": "Error: \'rowid\' must be a valid integer."}';
        # print "<html><body><h1>Error: This script only accepts GET requests.</h1></body></html>";
        exit;
        
    }
    
    # # Print the HTTP header
    # print "Content-Type: text/html\n\n";

    # # Print the body of the response
    # print "<html><body>";
    # print "<h1>Received Parameters:</h1>";
    # print "<p>rowid: $rowid</p>" if $rowid;
    # print "<p>p0: $p0</p>" if $p0;
    # print "<p>p1: $p1</p>" if $p1;
    # print "</body></html>";


    # # Define the path to the SQLite database and the query
    my $database_path = "/www/pages/iec104/db/iec104";
    my $query = "SELECT rowid,sid,fun,sadd,points,data_format FROM modbus_str WHERE rowid = '$rowid' AND connection_type='4'";

    # Prepare the command to execute using system()
    my $rowidCmd = "sqlite3 $database_path \"$query\"";
    
    my $rowidOutput = `$rowidCmd`;

    # # Check if the query output is empty (no result found)
    if ($rowidOutput eq '') {
        # If the rowid is not found, return HTTP 404 Not Found response
        print "HTTP/1.1 404 Not Found\n";
        print "Content-Type: application/json\n\n";  # HTTP header
        print '{"status": "error", "message": "Error: rowid \''.$rowid.'\' not found."}';
        exit;
    }
    

    # Use regular expression to match the format and convert to integers
    if (!($rowidOutput =~ /^(\d+)\|(\d+)\|(\d+)\|(\d+)\|(\d+)\|(\d+)$/)) {
        print "HTTP/1.1 500 Internal Server Error\n";
        print "Content-Type: application/json\n\n";  # HTTP header
        print '{"status": "error", "message": "Error: Wrong format received from sql result of rowid \''.$rowid.'\'."}';
        exit;
    } 

    my $fetchedRowid = int($1);  # Convert to integer
    my $slaveId = int($2);  # Convert to integer
    my $func = int($3);  # Convert to integer
    my $startAdd = int($4);  # Convert to integer
    my $points = int($5);  # Convert to integer
    my $dataFormat = int($6);  # Convert to integer
    
    # Check if the number of arguments provided in the query matches the points value
    my $expected_args = $points;  # Number of expected parameters
    my $provided_args = 0;

    # Initialize an array to store the values of p0, p1, p2, etc.
    my @args_array;

  

    # Check if 'p0', 'p1', 'p2', etc., exist in the query string
    for my $i (0 .. $provided_args - 1) {
        my $param = "p$i";
        if ($ENV{'QUERY_STRING'} =~ /$param=([^&]*)/) {
            push @args_array, $1;  # Store the value of p0, p1, etc., in the array
            $provided_args++;
        }
    }

    # Example query string (this should be fetched from the environment variable)
    my $query_string = $ENV{'QUERY_STRING'};  # This should be the actual query string from the request


    # Define the regular expression to match p0, p1, p2, ... dynamically
    my $param_pattern = qr/p(\d+)/;  # Matches p followed by any number (e.g., p0, p1, p2, ...)

    $i = 0;
    my $param_pattern = qr/p(\d+)=([^&]*)/;  # Matches p followed by any number, and extracts the value

    # Loop through all parameters starting from p0, p1, p2, ...
    while ($query_string =~ /$param_pattern/g) {
        my $param_value = $2;  # Extract the value of the current parameter (captured by second group)
        push @args_array, $param_value;  # Store the value in the array
        
        $provided_args++;  # Increment the counter for provided arguments
        # print "p$i = " . $args_array[$i] . "\n";
        $i++;
    }

    
    # Validate if the number of parameters matches the expected value based on 'points'
    if ($provided_args != $expected_args) {
        print "HTTP/1.1 500 Internal Server Error\n";
        print "Content-Type: application/json\n\n";  # HTTP header
        print '{"status": "error", "message": "Error: The number of arguments (p0, p1, ...) does not match the number of points. (Required '.$expected_args.' parameters)"}';
        exit;
    }

    

    # Print values from shared memory
    # printValuesFromSharedMemory(\@args_array, $dataFormat, $rowid, $points);

    # print "<br/><br/>Old data :: ";

    # Creating Modbus data shared memory identifier
    my $shared_mem_id = create_modbus_share_mem_address($fetchedRowid, $points, $dataFormat);

    if($shared_mem_id < 0)
    {
        print "HTTP/1.1 500 Internal Server Error\n";
        print "Content-Type: application/json\n\n";  # HTTP header
        print '{"status": "error", "message": "Error creating shared memory for modbus address."}';
        exit;
    }

    # Creating Modbus data timestamp shared memory identifier
    $shared_mem_id = create_modbus_timestamp_share_mem_address($fetchedRowid);

    if($shared_mem_id < 0)
    {
        print "HTTP/1.1 500 Internal Server Error\n";
        print "Content-Type: application/json\n\n";  # HTTP header
        print '{"status": "error", "message": "Error creating timestamp shared memory for modbus address."}';
        exit;
    }


    
    # get the values of p0, p1, p2, etc.
    for my $i (0 .. $#args_array) {
        # print "p$i = " . $args_array[$i] . "\n";

        # Determine the data format type based on the parameters or points
        my $dtype = $dataFormat;  # This should be set from the database query

        # Update shared memory for each parameter
        validate_and_update($i, \@args_array, $dtype, $rowid, $points);

    }

    # print "Hello\n";

    # updating timestamp for given rowid in shared memory
    updateCurrentTimeToSharedMemory($rowid);

    # readTimestampFromSharedMemory($rowid);

    # print "<br/><br/>NEw Data ::";

    # Print values from shared memory
    # printValuesFromSharedMemory(\@args_array, $dataFormat, $rowid, $points);

#  exit;
    
    # print "Hello\n\n";
    # print "Value 1: $val1\n";
    # print "Value 2: $val2\n";
    # print "Value 3: $val3\n";
    # print "Value 4: $val4\n";
    # print "Value 5: $val5\n";
    # print "Value 6: $val6\n";

    # print "$rowidOutput";

    # Execute the system command and capture the output
    # my $datecmd = "date1";
    # my $dateOutput = `$datecmd`;

    print "HTTP/1.1 200\n";
    print "Content-Type: application/json\n\n";  # HTTP header
    print '{"status": "success", "message": "Updated rowid \''.$rowid.'\' data."}';
    exit;

    

    # # If the date command fails, raise an exception
    # if ($? != 0) {
    #     print "HTTP/1.1 500 Internal Server Error\n";
    #     print "Content-Type: application/json\n\n";  # HTTP header
    #     print '{"status": "error", "message": "Error: Error executing command."}';
    #     # print "<html><body><h1>Error: This script only accepts GET requests.</h1></body></html>";
    #     exit;
    # }



};


# If there was an error, catch and print the exception
if ($@) {
    print "HTTP/1.1 500\n";
    print "Content-Type: application/json\n\n";  # HTTP header
    print '{"status": "success", "message": "'.$@.'"}';
    # print "Content-Type: text/html\n\n";  # HTTP header
    # print "<html><body><h1>An error occurred:</h1><pre>$@</pre></body></html>";
}