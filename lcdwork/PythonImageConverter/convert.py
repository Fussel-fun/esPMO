import PIL.Image


#ASCII Chars Used In Convert 

ASCII_CHARS = ["#", "."]


# Resize Image 

<<<<<<< Updated upstream
def resize_image(image, new_width = 168):
=======
def resize_image(image, new_width = 84):
>>>>>>> Stashed changes
    # Get Image Size 
    width, height = image.size
    # Calc Ratio of Height To Width
    ratio = height / width
    # Calc New Size By Mutlipying Width with Ratio    
    new_height = int(new_width * ratio) 
    # Create Resized Image 
    resized_image = image.resize((new_width, new_width))
    return (resized_image)

# Convert Pixel to GrayScale 

def make_gray(image):
    # "L" is Flag For image.convert to gray scale pixel
    garyscale_image = image.convert("L")
    return(garyscale_image)

# Convert Pixel To String Of ASACII CHARS
def ascii_pixel(image):
    # Store Data of Gray Scale to pixel
    pixels = image.getdata()
    #convert Every Singel Pixel To ACSII Char acording to GrayScale 
    chars =  "".join([ASCII_CHARS[pixel//128]for pixel in pixels])
    return chars

<<<<<<< Updated upstream
def main(new_width = 168):
=======
def main(new_width = 84):
>>>>>>> Stashed changes
    
    #Try Open Image 
    path = input("Enter a valid pathname to image: \n")
    try:
        image = PIL.Image.open(path)
    # if Path invalid 
    except:
        print(path, "No Path To Image try /my/path/image.png")
    #store New Image Data (Is Stored As One long String)
    new_image_data = ascii_pixel(make_gray(resize_image(image)))

    #format the String 
    # Get Length of list 
    pixel_count = len(new_image_data)
    ascii_image = "\n".join(new_image_data[i:(i+new_width)] for i in range(0, pixel_count, new_width))

    # Print Result
    print(ascii_image)
    # Open File called ascii_image.txt in write mode  
    with open("ascii_image.txt", "w") as f:
        # Write to file 
        f.write(ascii_image)


main()