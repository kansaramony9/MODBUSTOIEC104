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

        var formValues = $(this).serializeArray()

        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxCall',
            value: 'edit',
        })

        console.log(formValues)

        //ajax call to update configuration and  get uddated configuration in json (since url is not defined it is handled on the same php)
        $.ajax({
            dataType: 'json',
            type: 'post',
            data: formValues,
            success: function (result) {
                console.log(result)
                if (result !== 'fail') {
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
