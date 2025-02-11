#!/usr/bin/perl

# Assume this file name is writer.pl

# use IPC::SysV;


# Define syscall numbers for shmem operations
use constant {
    SYS_shmget => 0x0040,  # System call number for shmget
    SYS_shmat  => 0x0041,  # System call number for shmat
    SYS_shmdt  => 0x0042,  # System call number for shmdt
};

sub shmget {
    my ($key, $size, $flags) = @_;

    my $shmid = syscall(SYS_shmget, $key, $size, $flags);
    die "shmget failed: $!" if $shmid == -1;
    return $shmid;
}

#use these next two lines if the previous use fails.
eval 'sub IPC_CREAT {0001000}' unless defined &IPC_CREAT;
eval 'sub IPC_RMID {0}'        unless defined &IPC_RMID;

$key  = 12345;
$size = 80;
$message = "Pennyfarthingale.";

# Create the shared memory segment

$id = shmget($key, $size, &IPC_CREAT | 0777 ) or die "Can't shmget: $!";

# Place a string in itl
shmwrite( $id, $message, 0, 80 ) or die "Can't shmwrite: $!";


sleep 20;

# Delete it;
# shmget - Create or get a shared memory segment



shmctl( $id, &IPC_RMID, 0 ) or die "Can't shmctl: $! ";
cd 