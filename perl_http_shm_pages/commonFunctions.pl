#!/usr/bin/perl

# Define constants if not already defined
eval 'sub IPC_CREAT {0001000}' unless defined &IPC_CREAT;
eval 'sub IPC_RMID {0}'        unless defined &IPC_RMID;
# Other constants for shared memory
eval 'sub SHM_RDONLY {0x100}' unless defined &SHM_RDONLY;
eval 'sub SHM_RND {0x200}' unless defined &SHM_RND;

# Define syscall numbers for shmem operations
use constant {
    SYS_shmget => 0x0040,  # System call number for shmget
    SYS_shmat  => 0x0041,  # System call number for shmat
    SYS_shmdt  => 0x0042,  # System call number for shmdt
};

# Global key in hexadecimal format
$G_MODBUS_SHM_START_ADDR = 17060000;  # Modbus Data Shared Memory start address
$G_MODBUS_TIMESTAMP_SHM_START_ADDR = 17080000;  # Modbus Data last update timestamp in seconds Shared Memory Start address

# Function to create shared memory
sub create_modbus_share_mem_address {
    my ($rowid, $len, $dtype) = @_;

    # Using the global key (in hex format)
    my $key = $G_MODBUS_SHM_START_ADDR + $rowid;  # Unique key based on rowid

    my $size;

    # For binary, we need a byte size of 1; otherwise, 4 bytes for other datatypes
    if ($dtype == 1) {
        if ($len % 8 != 0) {
            $len = $len + (8 - ($len % 8));  # Adjust to multiple of 8
        }
        $size = $len;
    }
    else {
        $size = 4 * $len;  # For non-binary types, size is 4 * len
    }

    # Create the shared memory segment
    my $id = shmget($key, $size, &IPC_CREAT | 0777) or die "Can't shmget: $!";

    # Return the shared memory ID (or the object handle)
    return $id;
}

# Function to create modbus timestamp shared memory address
sub create_modbus_timestamp_share_mem_address {
    my ($rowid) = @_;

    # Using the global key (in hex format)
    my $key = $G_MODBUS_TIMESTAMP_SHM_START_ADDR + $rowid;  # Unique key based on rowid

    my $size = 8;

    

    # Create the shared memory segment
    my $id = shmget($key, $size, &IPC_CREAT | 0777) or die "Can't shmget: $!";

    # Return the shared memory ID (or the object handle)
    return $id;
}

sub updateValueToShareMemory {
    my ($key, $val, $position, $dtype, $points) = @_;
    print "Key : $key | val : $val | position : $position | dtype : $dtype | points : $points<br/>\n";
   
    my $shmid;
    my $ptr;

    # Determine the shared memory size based on data type
    my $size;
    if ($dtype == 1) {  # TYPE_BINARY (1 byte per point)
        $size = 1 * $points;
    } else {  # For other data types (4 bytes per point)
        $size = 4 * $points;
    }

    # Getting shared memory identifier for the given key
    $shmid = shmget($key, $size, 0666 | IPC_EXCL) or die "Can't shmget: $!";

    # Start writing to shared memory depending on the dtype
    my $packed_data;
    if ($dtype == 1) {  # TYPE_BINARY (unsigned char)
        $packed_data = pack("C", $val);  # Pack as a single byte
        shmwrite($shmid, $packed_data, $position, 1) or die "Can't shmwrite: $!";  # Write 1 byte at the specified position
    } elsif ($dtype == 2) {  # TYPE_SIGN_INT16 (signed short)
        $packed_data = pack("s", $val);  # Pack as a signed short

        # Reverse the byte order of the packed signed short data
        $packed_data = reverse($packed_data);

        shmwrite($shmid, $packed_data, $position * 2, 2) or die "Can't shmwrite: $!";  # Write 2 bytes at the specified position
    } elsif ($dtype == 3) {  # TYPE_UNSIGN_INT16 (unsigned short)
        $packed_data = pack("S", $val);  # Pack as an unsigned short

        # Reverse the byte order of the packed unsigned short data
        $packed_data = reverse($packed_data);

        shmwrite($shmid, $packed_data, $position * 2, 2) or die "Can't shmwrite: $!";  # Write 2 bytes at the specified position
    } elsif ($dtype == 4) {  # TYPE_SIGN_INT32 (signed int)
        $packed_data = pack("l", $val);  # Pack as a signed 32-bit integer

        # Swap bytes as byte 1, byte 0, byte 3, byte 2 for signed 32-bit integer
        my @bytes = unpack("C4", $packed_data);  # Unpack as 4 individual bytes
        # Swap bytes 1 with 0, and 3 with 2
        @bytes = ($bytes[1], $bytes[0], $bytes[3], $bytes[2]);

        # Repack the swapped bytes
        $packed_data = pack("C4", @bytes);

        shmwrite($shmid, $packed_data, $position * 4, 4) or die "Can't shmwrite: $!";  # Write 4 bytes at the specified position
    } elsif ($dtype == 5) {  # TYPE_UNSIGN_INT32 (unsigned int)
        $packed_data = pack("L", $val);  # Pack as an unsigned 32-bit integer

        # Swap bytes as byte 1, byte 0, byte 3, byte 2 for unsigned 32-bit integer
        my @bytes = unpack("C4", $packed_data);  # Unpack as 4 individual bytes
        # Swap bytes 1 with 0, and 3 with 2
        @bytes = ($bytes[1], $bytes[0], $bytes[3], $bytes[2]);

        # Repack the swapped bytes
        $packed_data = pack("C4", @bytes);

        shmwrite($shmid, $packed_data, $position * 4, 4) or die "Can't shmwrite: $!";  # Write 4 bytes at the specified position
    } elsif ($dtype == 6) {  # TYPE_FLOAT
        $packed_data = pack("f", $val);  # Pack as a float

        # Reverse the byte order of the packed float data
        $packed_data = reverse($packed_data);

        shmwrite($shmid, $packed_data, $position * 4, 4) or die "Can't shmwrite: $!";  # Write 4 bytes at the specified position
    } elsif ($dtype == 7) {  # TYPE_FLOAT_INVERSE
        $packed_data = pack("f", $val);  # Pack as a float (same as TYPE_FLOAT in this case)

        # Swap bytes as byte 1, byte 0, byte 3, byte 2 for float (inverse byte order)
        my @bytes = unpack("C4", $packed_data);  # Unpack the float into 4 individual bytes
        # Swap bytes 1 with 0, and 3 with 2
        @bytes = ($bytes[1], $bytes[0], $bytes[3], $bytes[2]);

        # Repack the swapped bytes
        $packed_data = pack("C4", @bytes);

        shmwrite($shmid, $packed_data, $position * 4, 4) or die "Can't shmwrite: $!";  # Write 4 bytes at the specified position
    } else {
        die "Unknown data type.\n";
    }
}


# Define the possible data types and their validation functions
sub validate_and_update {
    my ($i, $args_array_ref, $dtype, $rowid, $points) = @_;
    my $value = $args_array_ref->[$i];

    # Using the global key (in hex format)
    my $key = $G_MODBUS_SHM_START_ADDR + $rowid;  # Unique key based on rowid

    
     
    # Validate based on data type (dtype)
    if ($dtype == 1) {  # TYPE_BINARY
        if ($value =~ /^[01]$/) {  # Binary (0 or 1)
            updateValueToShareMemory($key, $value, $i, $dtype, $points);
        } else {
            die "Invalid value for Binary (p$i): $value\n";
        }
    } elsif ($dtype == 2 || $dtype == 3) {  # TYPE_SIGN_INT16 or TYPE_UNSIGN_INT16
        if ($value =~ /^-?\d+$/) {  # Integer validation
            updateValueToShareMemory($key, $value, $i, $dtype, $points);
        } else {
            die "Invalid value for Int16 (p$i): $value\n";
        }
    } elsif ($dtype == 4 || $dtype == 5) {  # TYPE_SIGN_INT32 or TYPE_UNSIGN_INT32
        if ($value =~ /^-?\d+$/) {  # Integer validation
            updateValueToShareMemory($key, $value, $i, $dtype, $points);
        } else {
            die "Invalid value for Int32 (p$i): $value\n";
        }
    } elsif ($dtype == 6 || $dtype == 7) {  # TYPE_FLOAT or TYPE_FLOAT_INVERSE
    
        if ($value =~ /^-?\d+(\.\d+)?$/) {  # Float validation
        
            updateValueToShareMemory($key, $value, $i, $dtype, $points);
        } else {
       
            die "Invalid value for Float (p$i): $value\n";
        }
    } else {
        die "Invalid data type (p$i): $value\n";
    }
}


# Function to read value from shared memory
sub readValueFromShareMemory {
    my ($key, $position, $dtype, $points) = @_;
    
    my $shmid;
    my $ptr;
    my $value;
    my $size;
    
    # Determine the size of the shared memory block based on the data type
    if ($dtype == 1) {  # TYPE_BINARY (1 byte per point)
        $size = $points;
    } else {  # For other data types (4 bytes per point)
        $size = 4 * $points;
    }
    
    # Getting shared memory identifier for given key
    $shmid = shmget($key, $size, 0666) or die "Can't shmget: $!";  # Open the shared memory block
    
    # Initialize a variable to hold the data read from shared memory
    my $var;
    
    # Read shared memory into a string using shmread
    shmread($shmid, $var, 0, $size) or die "Can't shmread: $!";  # Read the contents of shared memory
    
    # Start reading from shared memory depending on the dtype
    if ($dtype == 1) {  # TYPE_BINARY (unsigned char)
        $value = unpack("C", substr($var, $position, 1));  # Read 1 byte from the specified position
    } elsif ($dtype == 2) {  # TYPE_SIGN_INT16 (signed short)
        $value = unpack("s", substr($var, $position * 2, 2));  # Read 2 bytes from the specified position
    } elsif ($dtype == 3) {  # TYPE_UNSIGN_INT16 (unsigned short)
        $value = unpack("S", substr($var, $position * 2, 2));  # Read 2 bytes from the specified position
    } elsif ($dtype == 4) {  # TYPE_SIGN_INT32 (signed int)
        $value = unpack("l", substr($var, $position * 4, 4));  # Read 4 bytes from the specified position
    } elsif ($dtype == 5) {  # TYPE_UNSIGN_INT32 (unsigned int)
        $value = unpack("L", substr($var, $position * 4, 4));  # Read 4 bytes from the specified position
    } elsif ($dtype == 6) {  # TYPE_FLOAT
        my $data = substr($var, $position * 4, 4);  # Read 4 bytes from the specified position
        $data = reverse($data);

        $value = unpack("f", $data);  # Read 4 bytes from the specified position
    } elsif ($dtype == 7) {  # TYPE_FLOAT_INVERSE
        $value = unpack("f", substr($var, $position * 4, 4));  # Read 4 bytes from the specified position
    } else {
        print "Unknown data type.\n";
    }
    
    return $value;
}


# Function to print the values from shared memory for each parameter (p0, p1, p2, ...)
sub printValuesFromSharedMemory {
    my ($args_array_ref, $dataFormat, $rowid, $points) = @_;
    
    for my $i (0 .. $#{$args_array_ref}) {
        print "<br/>p$i = ";
        
        # Determine the data format type based on the parameters
        my $dtype = $dataFormat;  # This should be set from the database query
        
        # Read the value from shared memory for each parameter
        my $key = $G_MODBUS_SHM_START_ADDR + $rowid;  # Unique key based on rowid
        my $value = readValueFromShareMemory($key, $i, $dtype, $points);
        
        # Print the value
        print "$value\n";
    }
}

# function to write current timestamp for given rowid in shared memory address
sub updateCurrentTimeToSharedMemory {
    my ($rowid) = @_;

    # Define the shared memory key and the size required for the timestamp (seconds + milliseconds)
    my $key = $G_MODBUS_TIMESTAMP_SHM_START_ADDR + $rowid;  # Unique key based on rowid
    my $size = 8;  # Allocate space for the timestamp with milliseconds

    # Get the current timestamp from the 'date' command (seconds and milliseconds)
    my $timestamp_sec = `date +\%s`;  # Using date to get timestamp with milliseconds

    # Remove any trailing newline from the result
    chomp($timestamp_sec);

    # Pack the timestamp as a 64-bit long integer
    my $packed_timestamp = pack("l", $timestamp_sec);  # 'l' is the format for signed 32-bit long, use 'q' for 64-bit

    # Create the shared memory segment (create it with 0666 permissions)
    my $shmid = shmget($key, $size, 0666 | IPC_EXCL) or die "Can't shmget: $!";

    # Write the timestamp to shared memory
    shmwrite($shmid, $packed_timestamp, 0, length($packed_timestamp)) or die "Can't shmwrite: $!";

    print "Timestamp in seconds written to shared memory: $timestamp\n";


}

# function to read timestamp for given rowid from shared memory address
sub readTimestampFromSharedMemory {
    my ($rowid) = @_;

    # Define the shared memory key and the size required for the timestamp (seconds + milliseconds)
    my $key = $G_MODBUS_TIMESTAMP_SHM_START_ADDR + $rowid;  # Unique key based on rowid
    my $size = 8;  # Allocate space for the timestamp with milliseconds

    # Create the shared memory segment (create it with 0666 permissions)
    my $shmid = shmget($key, $size, 0666 | IPC_EXCL) or die "Can't shmget: $!";

    # Now let's read the timestamp back from shared memory
    my $read_data;
    shmread($shmid, $read_data, 0, $size) or die "Can't shmread: $!";

    # Unpack the data back to a 64-bit long integer
    my $read_timestamp = unpack("l", $read_data);  # 'l' is the format for signed 32-bit long (use 'q' for 64-bit)

    print "Timestamp read from shared memory: $read_timestamp\n";
    exit;
}

sub shmat {
    my ($shmid, $shmaddr, $flag) = @_;
    # System call to shmat
    return syscall(130, $shmid, $shmaddr, $flag);  # shmat system call number is 130 on many Linux systems
}

sub shmdt {
    my ($ptr) = @_;
    # System call to shmdt
    return syscall(131, $ptr);  # shmdt system call number is 131 on many Linux systems
}

# shmget - Create or get a shared memory segment
sub shmget {
    my ($key, $size, $flags) = @_;

    my $shmid = syscall(SYS_shmget, $key, $size, $flags);
    die "shmget failed: $!" if $shmid == -1;
    return $shmid;
}

# Return true to indicate successful module loading
1;

