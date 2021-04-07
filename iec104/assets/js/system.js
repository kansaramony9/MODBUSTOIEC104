function showProgressBar(message) {
    waitingDialog.show(message)
    function disableF5(e) {
        if ((e.which || e.keyCode) == 116) e.preventDefault()
    }
    history.pushState(null, null, location.href)

    //disable back-button, page reload on pressing f5 and prompts if user wants to reload page.
    $(window).on({
        keydown: disableF5,
        popstate: function (event) {
            history.go(1)
        },
        beforeunload: function (event) {
            // Cancel the event
            event.preventDefault() // If you prevent default behavior in Mozilla Firefox prompt will always be shown
            // Chrome requires returnValue to be set
            event.returnValue = ''
        },
    })
}
function hideProgressBar() {
    waitingDialog.hide()
    $(window).off()
}
function addZero(val) {
    return val < 10 ? '0' + val : val
}

function getTimeStamp() {
    var now = new Date()
    var now1 =
        now.getFullYear() +
        '-' +
        addZero(now.getMonth() + 1) +
        '-' +
        addZero(now.getDate()) +
        ' ' +
        addZero(now.getHours()) + // < 10 ? '0' + now.getHours() : now.getHours()) +
        ':' +
        addZero(now.getMinutes()) + // < 10 ? '0' + now.getMinutes() : now.getMinutes()) +
        ':' +
        addZero(now.getSeconds()) // < 10 ? '0' + now.getSeconds() : now.getSeconds())
    return now1
}

/* Device Name */
$(function () {
    // disabling page reload onform submit and updates system device name
    $('#deviceNameForm').on('submit', function (event) {
        event.preventDefault()

        var formValues = $(this).serializeArray()
        console.log(formValues)
        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxCallDeviceName',
            value: 'edit',
        })

        //ajax call to update configuration
        $.ajax({
            type: 'post',
            data: formValues,
            success: function (result) {
                console.log(result)
                if (result === 'success') {
                    console.log($('#signout'))

                    alert('updated')
                } else {
                    alert(
                        'Could not update device name. Check file exists or not'
                    )
                }
            },
        })
    })
})

/* Device Name Ends*/

/* System Time */

//ajax call to update system time manual/open
function setSystemTime(systemTimeDate) {
    let ntpStatus = $('#ntpSwitch').prop('checked') ? '1' : '0'

    $.ajax({
        type: 'post',
        data: {
            ajaxCallSystemTime: 'setSystemtime',
            ntpStatus: ntpStatus,
            systemTimeStamp: systemTimeDate,
        },
        success: function (result) {
            console.log(result)
            if (result === 'success') {
                alert('updated')
            } else {
                alert(result)
            }
        },
    })
}

function enableDisableDOMElement(ntpState) {
    if (ntpState === false) {
        ntpStatus = '0'

        $('#ntpmsg').hide()
        $('#manualSystemTime').removeAttr('disabled')
        $('#manualSystemDate').removeAttr('disabled')
        $('#copysystemtime').removeAttr('disabled')
        $('#autotime').removeAttr('disabled')
        $('#apply').removeAttr('disabled')
        $('#cancel').removeAttr('disabled')
    } else {
        ntpStatus = '1'

        $('#ntpmsg').show()
        $('#manualSystemTime').attr('disabled', true)
        $('#manualSystemDate').attr('disabled', true)
        $('#copysystemtime').attr('disabled', true)
        $('#autotime').attr('disabled', true)
        $('#apply').attr('disabled', true)
        $('#cancel').attr('disabled', true)
    }
    return ntpStatus
}
$(function () {
    $('input[data-bootstrap-switch]').each(function () {
        $(this).bootstrapSwitch('state', $(this).prop('checked'))
    })
    enableDisableDOMElement($('#ntpSwitch').prop('checked'))

    // disabling page reload onform submit and updates time zone
    $('#timeZoneSaveButton').on('click', function () {
        var formValues = [{ name: 'timezone', value: $('#timezone').val() }]

        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxCallSystemTime',
            value: 'edittimezone',
        })
        console.log(formValues)

        $.ajax({
            type: 'post',
            data: formValues,
            success: function (result) {
                if (result !== 'fail') {
                    alert('updated')
                } else {
                    alert('Could not update Time zone name.')
                }
            },
        })
    })

    //-------------NTP toggle switch----------//

    $('#ntpSwitch').on('change', function () {
        showProgressBar('Please wait')
        ntpStatus = enableDisableDOMElement($(this).prop('checked'))
        // console.log($(this).prop("checked"));
        // if ($(this).prop("checked") === true) {
        //   ntpStatus = "0";

        //   $("#ntpmsg").hide();
        //   $("#manualSystemTime").removeAttr("disabled");
        //   $("#manualSystemDate").removeAttr("disabled");
        //   $("#copysystemtime").removeAttr("disabled");
        //   $("#autotime").removeAttr("disabled");
        //   $("#apply").removeAttr("disabled");
        //   $("#cancel").removeAttr("disabled");
        // } else {
        //   ntpStatus = "1";

        //   $("#ntpmsg").show();
        //   $("#manualSystemTime").attr("disabled", true);
        //   $("#manualSystemDate").attr("disabled", true);
        //   $("#copysystemtime").attr("disabled", true);
        //   $("#autotime").attr("disabled", true);
        //   $("#apply").attr("disabled", true);
        //   $("#cancel").attr("disabled", true);
        // }

        $.ajax({
            type: 'POST',
            data: {
                ajaxCallSystemTime: 'editntp',
                status: ntpStatus,
            },
            success: function (result) {
                hideProgressBar()
                if (result !== 'fail') {
                    console.log('updated')
                } else {
                    console.log('Could not update ntp status.')
                }
            },
        })
    })

    //-------------Time And Date Setup----------//
    $('#copysystemtime').on('click', function () {
        $('#mnewt').val(getTimeStamp())
    })

    //sets system time manual mode
    $('#setMnuallySystemTimeForm').on('submit', function (event) {
        event.preventDefault()

        let systemTimeDate = `${$('#manualSystemDate').val()} ${$(
            '#manualSystemTime'
        ).val()}`

        setSystemTime(systemTimeDate)
    })

    //sets system time auto mode
    $('#setSameAsSystimeForm').on('submit', function (event) {
        event.preventDefault()

        let systemTimeDate = $('#mnewt').val() //.split(' ')

        setSystemTime(systemTimeDate)
    })

    // Time Picker
    $('.timepicker0').timepicker({
        minuteStep: 1,
        secondStep: 1,
        showSeconds: true,
        showMeridian: false,
        showInputs: false,
    })

    //Date Picker
    $('#manualSystemDate').datepicker({
        todayHighlight: true,
        autoclose: true,
        drops: 'down',
        format: 'yyyy-mm-dd',
        zIndexOffset: 3001,
    })

    function cancelFun() {
        viewinfo('systemtime')
    }
})

/* System Time Ends*/

/* System Management */

var old_pass = ''

//sets Error for particular input and shows error msg
function setError(targetID, msg) {
    $('#' + targetID)
        .parent()
        .next('p')
        .html(msg)

    $('#' + targetID)
        .closest('.input-group')
        .addClass('has-error')

    $('#' + targetID)[0].setCustomValidity(msg)
}

//clear error set on input and also message
function clearError(targetID) {
    $('#' + targetID)
        .parent()
        .next('p')
        .html('')

    $('#' + targetID)
        .closest('.input-group')
        .removeClass('has-error')
    $('#' + targetID)[0].setCustomValidity('')
}

//checks if old password is correct or not
function checkOldPassword(e) {
    if ($('#oldpass').val() === old_pass) {
        clearError(e.target.id)
    } else {
        setError(e.target.id, 'Old password does not match.')
    }
}

//avoids entering new password same as old password
function cmpOldNewPassword(e) {
    if ($('#oldpass').val() == $('#newpass').val()) {
        setError(e.target.id, "Old and new password can't be same.")
    } else {
        clearError(e.target.id)
    }
}

//confirms new password
function validatePassword(e) {
    if ($('#newpass').val() != $('#retypepass').val()) {
        setError(e.target.id, "Password doesn't match")
    } else {
        clearError(e.target.id)
    }
}

//show/hides password in text format
function showHidePassword(e) {
    const inputPassId = $('#' + e.target.id)
        .parent()
        .prev('input')[0]

    const type =
        inputPassId.getAttribute('type') === 'password' ? 'text' : 'password'
    inputPassId.setAttribute('type', type)
    // toggle the eye slash icon
    $(this).toggleClass('fa-eye-slash')

    $(this).toggleClass('fa-eye')
}

$(window).on('load', function () {
    // $('#changePasswordForm')[0].reset()
    setTimeout(() => $('#changePasswordForm')[0].reset(), 200)
})
$(function () {
    $.ajax({
        dataType: 'json',
        type: 'post',
        data: { ajaxCallSystemManagement: 'getPassword' },
        success: function (result) {
            console.log('getPassword')
            if (result === 'fail') {
                old_pass = ''
            } else {
                old_pass = result['password']
            }

            $('#oldpass').on('input', checkOldPassword)
            $('#newpass').on('input', cmpOldNewPassword)
            $('#retypepass').on('input', validatePassword)
        },
    })

    //attach on click event for show/hide password for <i class="fa fa-eye"> </i>
    $('#togglePassword1, #togglePassword2, #togglePassword3').on(
        'click',
        showHidePassword
    )

    // change password
    $('#changePasswordForm').on('submit', function (event) {
        event.preventDefault()

        var formValues = $(this).serializeArray()
        console.log(formValues)
        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxCallSystemManagement',
            value: 'changePassword',
        })

        //ajax call to change password
        $.ajax({
            type: 'post',
            data: formValues,
            success: function (result) {
                if (result !== 'fail') {
                    alert('Password is changed successfully!')
                    $('#signout')[0].click()
                } else {
                    alert('Something went wrong please try again!')
                }
            },
        })
    })

    function getCurrentPort() {
        $.ajax({
            method: 'post',
            data: {
                ajaxCallSystemManagement: 'getCurrentPort',
            },
            success: function (result) {
                $('#oldport')[0].innerHTML = result
            },
        })
    }

    function setPort(newPort) {
        showProgressBar('Changing Port....')
        oldPort = $('#oldport')[0].innerHTML
        reloadPageHREF = $('#reloadPageLink').val()
        reloadPageHREF = reloadPageHREF.replace(oldPort, newPort)
        $('#reloadPageLink').val(reloadPageHREF)
        //once port changes it won't be able to access ajax.success method so setting timeout
        setTimeout(() => {
            hideProgressBar()
            location.replace(reloadPageHREF)
        }, 5000)
        $.ajax({
            method: 'post',
            data: {
                ajaxCallSystemManagement: 'setport',
                oldPort: oldPort,
                newPort: newPort,
            },
            success: function (result) {
                console.log(result)
                if (result === 'fail') {
                    alert('Error setting default port.')
                } else {
                    alert('Default port set successfully!')
                    getCurrentPort()
                }
            },
        })
    }

    //set default port
    $('#setDefaultPortButton').on('click', function () {
        defaultPort = 80
        setPort(defaultPort)
    })

    //set new http port
    $('#setPortForm').on('submit', function (e) {
        console.log(e)
        e.preventDefault()
        newPort = $('#newHTTPPort').val()
        setPort(newPort)
    })

    //uploadFirmware
    $('#uploadFirmwareForm').on('submit', function (e) {
        e.preventDefault()
        showProgressBar('Please wait until firmware is updated...')
        // Create an FormData object
        var data = new FormData(this)

        data.append('ajaxCallSystemManagement', 'uploadFirmware')
        data.forEach(value => {
            console.log(value)
        })
        $.ajax({
            type: 'POST',
            data: data,
            contentType: false,
            cache: false,
            processData: false,
            success: function (result) {
                console.log(result)

                hideProgressBar()
                alert(result)
                if (!result.includes('Error') && !result.includes('Wrong')) {
                    alert('Signing out')
                    $('#signout')[0].click()
                }
            },
        })
        // $.ajax({
        //     type: 'POST',
        //     enctype: 'multipart/form-data',
        //     data: data,
        //     processData: false,
        //     contentType: false,
        //     cache: false,
        //     timeout: 600000,
        //     success: function (data) {
        //         $('#result').text(data)
        //         console.log('SUCCESS : ', data)
        //         $('#btnSubmit').prop('disabled', false)
        //     },
        //     error: function (e) {
        //         $('#result').text(e.responseText)
        //         console.log('ERROR : ', e)
        //         $('#btnSubmit').prop('disabled', false)
        //     },
        // })
    })

    //generates export settings tar gz
    $('#exportSettingsButton').on('click', function (e) {
        showProgressBar('Please Wait.....')

        $.ajax({
            type: 'post',
            data: { ajaxCallSystemManagement: 'exportSettings' },
            success: function (result) {
                hideProgressBar()

                if (result === 'success') {
                    alert('Exported Settings successfully')
                    window.location.href =
                        'export_settings/export_settings.tar.gz'
                } else {
                    alert(result)
                }
            },
        })
    })

    //import Settings
    $('#importSettingsForm').on('submit', function (e) {
        showProgressBar('Please Wait.....')

        e.preventDefault()

        // Create an FormData object
        var data = new FormData(this)

        data.append('ajaxCallSystemManagement', 'importSettings')
        data.forEach(value => {
            console.log(value)
        })

        $.ajax({
            type: 'POST',
            data: data,
            contentType: false,
            cache: false,
            processData: false,
            success: function (data) {
                console.log(data)
                hideProgressBar()
                if (data === 'success') {
                    alert('Imported Settings successfully')
                    $('#signout')[0].click()
                } else {
                    alert(data)
                }
            },
        })
    })

    //factory settings:- resets to default settings
    $('#loadFactorySettingsButton').on('click', function () {
        showProgressBar('Please Wait.....')

        $.ajax({
            type: 'post',
            data: { ajaxCallSystemManagement: 'loadFactorySettings' },
            success: function (result) {
                hideProgressBar('Please Wait.....')

                if (result === 'success') {
                    alert('All settings set to default')
                    $('#signout')[0].click()
                } else {
                    alert(result)
                }
            },
        })
    })
})
/* System Management Ends*/
