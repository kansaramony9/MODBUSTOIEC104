console.log(`sessionid ${sessionStorage.getItem('sessionID')}`)
var temp = sessionStorage.getItem('sessionID')
console.log('session id :: ' + sessionStorage.getItem('sessionID'))
if (!sessionStorage.getItem('sessionID')) {
    console.error('session not found')
    alert('Please Login')
    location.href = 'index.php'
}
