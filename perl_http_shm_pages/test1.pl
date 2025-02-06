#!/usr/bin/perl
# No 'use strict' and no 'use CGI'
# use DBI;

# Enable exception handling by wrapping the entire script in eval
eval {

    # Check if the request is a GET request
    if ($ENV{'REQUEST_METHOD'} ne 'GET') {
        print "Content-Type: text/html\n\n";  # HTTP header
        print "<html><body><h1>Error: This script only accepts GET requests.</h1></body></html>";
        exit;
    }

    # Get parameters from the URL (GET request)
    my $rowid = $ENV{'QUERY_STRING'} =~ /rowid=([^&]*)/ ? $1 : '';
    my $p0 = $ENV{'QUERY_STRING'} =~ /p0=([^&]*)/ ? $1 : '';
    my $p1 = $ENV{'QUERY_STRING'} =~ /p1=([^&]*)/ ? $1 : '';

    # Validate if 'rowid' is an integer
    if ($rowid =~ /^\d+$/) {
        # 'rowid' is a valid integer
    } else {
        print "Content-Type: text/html\n\n";  # HTTP header
        print "<html><body><h1>Error: 'rowid' must be a valid integer.</h1></body></html>";
        exit;
    }

    # Define the path to the SQLite database and the query
    my $database_path = "my_database.db";
    my $query = "SELECT * FROM my_table WHERE rowid = $rowid;";

    # Prepare the command to execute using system()
    my $command = "sqlite3 $database_path \"$query\"";
    my $date = "date";


    # Execute the system command and capture the output
    my $output = `$date1`;

    # If the date command fails, raise an exception
    if ($? != 0) {
        die "Error executing date command: $!\n";
    }

    # Print the HTTP header
    print "Content-Type: text/html\n\n";

    # Print the body of the response
    print "<html><body>";
    print "<h1>Received Parameters:</h1>";
    print "<p>rowid: $rowid</p>" if $rowid;
    print "<p>p0: $p0</p>" if $p0;
    print "<p>p1: $p1</p>" if $p1;
    print "<p>Output:\n$output</p>" if $output;
    print "</body></html>";
};

# If there was an error, catch and print the exception
if ($@) {
    print "Content-Type: text/html\n\n";  # HTTP header
    print "<html><body><h1>An error occurred:</h1><pre>$@</pre></body></html>";
}