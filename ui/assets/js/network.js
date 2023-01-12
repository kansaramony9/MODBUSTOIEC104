//$("input[name='sex']:checked").val()
//$("input[name=sex][value=f]").prop('checked', true);

function stateAttribute(formid) {
    let state = $(`#${formid} input[name='ip']:checked`).val()
    const otherEthernetGateway = $(
        `#${formid.includes('eth1') ? 'eth2Form' : 'eth1Form'} #defaultgateway`
    ).val()

    if (state == 'dhcp') {
        $(`#${formid} #ipaddress`).attr({ disabled: true })
        $(`#${formid} #ipsubnetmask`).attr('disabled', true)
        $(`#${formid} #defaultgateway`).attr('readonly', true)
        $(`#${formid} #prednsaddress`).attr('disabled', true)
        $(`#${formid} #altdnsaddress`).attr('disabled', true)
        // document.getElementById('ipaddress').style.cursor = 'not-allowed'
        // document.getElementById('ipsubnetmask').style.cursor = 'not-allowed'
        // document.getElementById('defaultgateway').style.cursor = 'not-allowed'
        // document.getElementById('prednsaddress').style.cursor = 'not-allowed'
        // document.getElementById('altdnsaddress').style.cursor = 'not-allowed'
        $(`#${formid} #ipaddress`).css('cursor', 'not-allowed')
        $(`#${formid} #ipsubnetmask`).css('cursor', 'not-allowed')
        $(`#${formid} #defaultgateway`).css('cursor', 'not-allowed')
        $(`#${formid} #prednsaddress`).css('cursor', 'not-allowed')
        $(`#${formid} #altdnsaddress`).css('cursor', 'not-allowed')
    } else {
        $(`#${formid} #ipaddress`).removeAttr('disabled', false)
        $(`#${formid} #ipsubnetmask`).removeAttr('disabled', false)

        $(`#${formid} #defaultgateway`).attr(
            'readonly',
            otherEthernetGateway.trim() !== ''
        )

        $(`#${formid} #prednsaddress`).removeAttr('disabled', false)
        $(`#${formid} #altdnsaddress`).removeAttr('disabled', false)
        $(`#${formid} #ipaddress`).css('cursor', 'auto')
        $(`#${formid} #ipsubnetmask`).css('cursor', 'pointer')
        $(`#${formid} #defaultgateway`).css('cursor', 'auto')
        $(`#${formid} #prednsaddress`).css('cursor', 'auto')
        $(`#${formid} #altdnsaddress`).css('cursor', 'auto')
        // document.getElementById('ipaddress').style.cursor = 'auto'
        // document.getElementById('ipsubnetmask').style.cursor = 'pointer'
        // document.getElementById('defaultgateway').style.cursor = 'auto'
        // document.getElementById('prednsaddress').style.cursor = 'auto'
        // document.getElementById('altdnsaddress').style.cursor = 'auto'
    }
}

/*------Change state--------*/
$('form input[type=radio][name=ip]').change(function (e) {
    const formid = $(e.target).closest('form').attr('id')
    stateAttribute(formid)

    // let state = ''
    // if (this.value == 'dhcp') {
    //     state = this.value
    //     stateAttribute(state, formid)
    // }
    // if (this.value == 'manual') {
    //     // state = this.value
    //     stateAttribute(state, formid)
    // }
})
/*------!.Change state--------*/

$(function () {
    // state = $("input[name='ip']:checked").val()
    stateAttribute('eth1Form')
    stateAttribute('eth2Form')

    // $('#destination')
    // //get network summary
    // $.ajax({
    //     dataType: 'json',
    //     type: 'post',
    //     data: { ajaxCall: 'getNetworkSummary' },
    //     success: function (result) {
    //         console.log(result)
    //         if (result !== 'fail') {
    //             let ipv4Details = result['ipv4']
    //             let dnsDetails = result['dns']

    //             ipv4Details['Method'].trim().toLowerCase() === 'dhcp'
    //                 ? $('input[name=ip][value=dhcp]').prop('checked', true)
    //                 : $('input[name=ip][value=manual]').prop('checked', true)

    //             $('#ipaddress').val(ipv4Details['Address'].trim())
    //             $('#ipsubnetmask').val(ipv4Details['Netmask'].trim())
    //             $('#defaultgateway').val(ipv4Details['Gateway'].trim())
    //             // result['parity'] === '0' ? $('#parity').val('none') : null

    //             $('#prednsaddress').val(dnsDetails[0].trim())
    //             $('#altdnsaddress').val(dnsDetails[1].trim())
    //         } else {
    //             alert('Could not get configuration details')
    //         }
    //     },
    // })

    // disabling page reload onform submit and updates network configuration

    $('#eth1Form').on('submit', function (event) {
        // alert('Form submitted')
        event.preventDefault()
        let isEthernetNoKeyPresent = false

        formValues =
            $("#eth1Form input[name='ip']:checked").val() !== 'dhcp'
                ? $('#eth1Form').serializeArray()
                : [
                      {
                          name: 'ip',
                          value: $("#eth1Form input[name='ip']:checked").val(),
                      },
                  ]

        for (const key in formValues) {
            if (formValues[key].name.includes('eth_no')) {
                isEthernetNoKeyPresent = true
            }
        }

        if (!isEthernetNoKeyPresent) {
            formValues.push({
                name: 'eth_no',
                value: $('#eth1Form input[name="eth_no"]').val(),
            })
        }
        formValues.push({
            name: 'ajaxCall',
            value: 'edit',
        })

        console.log(formValues)
        waitingDialog.show('Please wait. Page will reload after update.')

        //ajax call to update configuration and  get uddated configuration in json (since url is not defined it is handled on the same php)
        $.ajax({
            //dataType: 'json',
            type: 'post',
            data: formValues,
            success: function (result) {
                //waitingDialog.hide()
                console.log(result)
                if (result === 'success') {
                    // $('#baudrate').val(result['baudrate'])
                    // $('#databits').val(result['databit'])
                    // $('#stopbit').val(result['stopbit'])
                    // $('#parity').val(result['ip4'])

                    // description = $('#description').val()
                    // baudrate = $('#baudrate').val()
                    // databit = $('#databit').val()
                    // stopbit = $('#stopbit').val()
                    // parity = $('#parity').val()
                    // aldc = $('#aldc').val()

                    alert('Updated')
                } else {
                    alert('Could not update configuration')
                }
                location.reload()
            },
        })
    })

    $('#eth2Form').on('submit', function (event) {
        // alert('Form submitted')
        let isEthernetNoKeyPresent = false
        event.preventDefault()

        formValues =
            $("#eth2Form input[name='ip']:checked").val() !== 'dhcp'
                ? $('#eth2Form').serializeArray()
                : [
                      {
                          name: 'ip',
                          value: $("#eth2Form input[name='ip']:checked").val(),
                      },
                  ]

        for (const key in formValues) {
            if (formValues[key].name.includes('eth_no')) {
                isEthernetNoKeyPresent = true
            }
        }
        if (!isEthernetNoKeyPresent) {
            formValues.push({
                name: 'eth_no',
                value: $('#eth2Form input[name="eth_no"]').val(),
            })
        }
        formValues.push({
            name: 'ajaxCall',
            value: 'edit',
        })
        console.log(formValues)
        waitingDialog.show('Please wait. Page will reload after update.')
        //ajax call to update configuration and  get uddated configuration in json (since url is not defined it is handled on the same php)
        $.ajax({
            //dataType: 'json',
            type: 'post',
            data: formValues,
            success: function (result) {
                console.log(result)
                //waitingDialog.hide()
                if (result === 'success') {
                    // $('#baudrate').val(result['baudrate'])
                    // $('#databits').val(result['databit'])
                    // $('#stopbit').val(result['stopbit'])
                    // $('#parity').val(result['ip4'])

                    // description = $('#description').val()
                    // baudrate = $('#baudrate').val()
                    // databit = $('#databit').val()
                    // stopbit = $('#stopbit').val()
                    // parity = $('#parity').val()
                    // aldc = $('#aldc').val()

                    alert('Updated')
                } else {
                    alert('Could not update configuration')
                }
            },
        })
        location.reload()
    })
})
