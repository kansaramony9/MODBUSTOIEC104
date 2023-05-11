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

function onTLSEnableChange(selectedObj) {
    const opt = selectedObj.value
    let requiredFlag = false,
        readOnlyFlag = false,
        disabledFlag = false
    if (opt == 1) {
        console.log('TLS Enabled')

        requiredFlag = true
        readOnlyFlag = false
        disabledFlag = false
    } else {
        console.log('TLS Disabled')
        requiredFlag = false
        readOnlyFlag = true
        disabledFlag = true
    }

    $(`#tls_own_key_file`).attr('disabled', readOnlyFlag)
    $(`#tls_own_cert_file`).attr('disabled', readOnlyFlag)
    $(`#tls_ca_cert_file`).attr('disabled', readOnlyFlag)
    $(`#tls_allowed_cert_file`).attr('disabled', readOnlyFlag)
    $(`#tls_min_version`).attr('disabled', disabledFlag)

    // $(`#tls_own_key_file`).attr('required', requiredFlag)
    // $(`#tls_own_cert_file`).attr('required', requiredFlag)
    // $(`#tls_ca_cert_file`).attr('required', requiredFlag)
    // $(`#tls_allowed_cert_file`).attr('required', requiredFlag)
    $(`#tls_min_version`).attr('required', requiredFlag)
}

$(function () {
    // $.ajax({
    //     dataType: 'json',
    //     type: 'post',
    //     data: { ajaxCall: 'getIECConfig' },
    //     success: function (result) {
    //         if (result !== 'fail') {
    //             $('#port').val(result['port'])
    //             $('#ip1').val(result['ip1'])
    //             $('#ip2').val(result['ip2'])
    //             $('#ip3').val(result['ip3'])
    //             $('#ip4').val(result['ip4'])
    //             $('#stime').val(result['stime'])
    //             $('#outtime').val(result['outtime'])
    //             $('#ctype').val(result['ctype'])
    //             $('#t0').val(result['t0'])
    //             $('#t2').val(result['t2'])
    //             $('#k').val(result['k'])
    //             $('#t1').val(result['t1'])
    //             $('#t3').val(result['t3'])
    //             $('#w').val(result['w'])
    //             $('#asdu').val(result['asdu'])
    //             $('#p1').val(result['p1'])
    //             $('#p2').val(result['p2'])
    //             $('#p3').val(result['p3'])
    //             $('#p4').val(result['p4'])
    //             $('#penable').val(result['penable'])
    //             $('#ctime').val(result['ctime'])
    //         } else {
    //             alert('Could not update configuration')
    //         }
    //     },
    // })

    // disabling page reload onform submit and updates modbus device
    $('#updateChannelForm').on('submit', function (event) {
        event.preventDefault()

        var formValues = new FormData(this)

        var formParams = $(this).serializeArray()

        $.each(formParams, function (i, val) {
            formValues.append(val.name, val.value)
        })

        //to differentiate ajax call for php
        formValues.append('ajaxCall', 'edit')

        // console.log(formValues)
        // formValues.append('formdata', formValues1)
        // console.log(formValues['formdata'])
        // return
        // showProgressBar('Please wait')
        //ajax call to update configuration and  get uddated configuration in json (since url is not defined it is handled on the same php)
        $.ajax({
            // dataType: 'json',
            type: 'post',
            data: formValues,
            contentType: false,
            cache: false,
            processData: false,
            success: function (result) {
                // hideProgressBar()
                console.log(result)
                if (result === 'success') {
                    // $('#port').val(result['port'])
                    // $('#ip1').val(result['ip1'])
                    // $('#ip2').val(result['ip2'])
                    // $('#ip3').val(result['ip3'])
                    // $('#ip4').val(result['ip4'])
                    // $('#stime').val(result['stime'])
                    // $('#outtime').val(result['outtime'])
                    // $('#ctype').val(result['ctype'])
                    // $('#t0').val(result['t0'])
                    // $('#t2').val(result['t2'])
                    // $('#k').val(result['k'])
                    // $('#t1').val(result['t1'])
                    // $('#t3').val(result['t3'])
                    // $('#w').val(result['w'])
                    // $('#asdu').val(result['asdu'])
                    // $('#p1').val(result['p1'])
                    // $('#p2').val(result['p2'])
                    // $('#p3').val(result['p3'])
                    // $('#p4').val(result['p4'])
                    // $('#penable').val(result['penable'])
                    // $('#ctime').val(result['ctime'])
                    alert('updated')
                } else {
                    alert('Could not update configuration')
                }
            },
        })
    })
})
