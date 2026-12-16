#include <asm-generic/errno-base.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/usb.h>

#define USB_VENDOR_ID (0x0079)
#define USB_PRODUCT_ID (0x1844)


#define PRINT_USB_INTERFACE_DESCRIPTOR( i )                         \
{                                                                   \
    pr_info("USB_INTERFACE_DESCRIPTOR:\n");                         \
    pr_info("-----------------------------\n");                     \
    pr_info("bLength: 0x%x\n", i.bLength);                          \
    pr_info("bDescriptorType: 0x%x\n", i.bDescriptorType);          \
    pr_info("bInterfaceNumber: 0x%x\n", i.bInterfaceNumber);        \
    pr_info("bAlternateSetting: 0x%x\n", i.bAlternateSetting);      \
    pr_info("bNumEndpoints: 0x%x\n", i.bNumEndpoints);              \
    pr_info("bInterfaceClass: 0x%x\n", i.bInterfaceClass);          \
    pr_info("bInterfaceSubClass: 0x%x\n", i.bInterfaceSubClass);    \
    pr_info("bInterfaceProtocol: 0x%x\n", i.bInterfaceProtocol);    \
    pr_info("iInterface: 0x%x\n", i.iInterface);                    \
    pr_info("\n");                                                  \
}

#define PRINT_USB_ENDPOINT_DESCRIPTOR( e )                          \
{                                                                   \
    pr_info("USB_ENDPOINT_DESCRIPTOR:\n");                          \
    pr_info("------------------------\n");                          \
    pr_info("bLength: 0x%x\n", e.bLength);                          \
    pr_info("bDescriptorType: 0x%x\n", e.bDescriptorType);          \
    pr_info("bEndPointAddress: 0x%x\n", e.bEndpointAddress);        \
    pr_info("bmAttributes: 0x%x\n", e.bmAttributes);                \
    pr_info("wMaxPacketSize: 0x%x\n", e.wMaxPacketSize);            \
    pr_info("bInterval: 0x%x\n", e.bInterval);                      \
    pr_info("\n");                                                  \
}

static int gamecube_usb_probe(struct usb_interface *interface, const struct usb_device_id *id) {
    unsigned int i;
    unsigned int endpoints_count;
    struct usb_host_interface *iface_desc = interface->cur_altsetting;

    dev_info(&interface->dev, "USB Driver Probed: Vendor ID : 0x%02x,\t"
             "Product ID : 0x%02x\n", id->idVendor, id->idProduct);
             
    endpoints_count = iface_desc->desc.bNumEndpoints;
    
    // PRINT_USB_INTERFACE_DESCRIPTOR(iface_desc->desc);
    
    for ( i = 0; i < endpoints_count; i++ ) {
        PRINT_USB_ENDPOINT_DESCRIPTOR(iface_desc->endpoint[i].desc);
        urb *new_urb = usb_alloc_urb(0, GFP_KERNEL);
        if (new_urb == NULL) { return ENOMEM; }
        usb_device *usbdev = interface_to_usbdev(interface);
        unsigned recieve_pipe = usb_rcvintpipe(usbdev, iface_desc->endpoint[i].bEndpointAddress)
        usb_fill_int_urb(
            new_urb,
            usbdev,
        );
    }



    interface->


    return 0; // Return 0 to say "I got this"
}

static void gamecube_usb_disconnect(struct usb_interface *interface) {
    dev_info(&interface->dev, "USB Driver Disconnected\n");
}

const struct usb_device_id gamecube_usb_table[] = {
    { USB_DEVICE( USB_VENDOR_ID, USB_PRODUCT_ID ) },
    { } /* Terminating entry */
};

MODULE_DEVICE_TABLE(usb, gamecube_usb_table);

static struct usb_driver gamecube_driver = {
    .name       = "gamecube_driver",
    .probe      = gamecube_usb_probe,
    .disconnect = gamecube_usb_disconnect,
    .id_table   = gamecube_usb_table,
};

module_usb_driver(gamecube_driver);


MODULE_LICENSE("GPL");
MODULE_AUTHOR("Harper Nordin: harper.nordin@gmail.com");
MODULE_DESCRIPTION("An insane way to achieve nothing");
MODULE_VERSION("0.1");
