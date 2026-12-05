import numpy as np
import matplotlib.pyplot as plt
from scipy.interpolate import CubicSpline

# Δεδομένα
sizes = np.array([10_000, 100_000, 1_000_000])
counting = np.array([10_000, 100_000, 1_000_000])
radix = np.array([80_000, 800_000, 8_000_000])
bucket = np.array([60_946, 2_687_875, 23_302_192])

# Δημιουργία πιο ομαλής καμπύλης με Cubic Spline Interpolation
sizes_smooth = np.linspace(sizes.min(), sizes.max(), 500)
counting_spline = CubicSpline(sizes, counting)
radix_spline = CubicSpline(sizes, radix)
bucket_spline = CubicSpline(sizes, bucket)

counting_smooth = counting_spline(sizes_smooth)
radix_smooth = radix_spline(sizes_smooth)
bucket_smooth = bucket_spline(sizes_smooth)

# Σχεδίαση της καμπύλης
plt.figure(figsize=(8, 6))

plt.plot(sizes_smooth, counting_smooth, label='Counting', linestyle='-', color='blue')
plt.plot(sizes_smooth, radix_smooth, label='Radix', linestyle='-', color='green')
plt.plot(sizes_smooth, bucket_smooth, label='Bucket', linestyle='-', color='red')

# Προσθήκη markers (bullets) στα αρχικά σημεία δεδομένων
plt.scatter(sizes, counting, color='blue', marker='o', label='_nolegend_')
plt.scatter(sizes, radix, color='green', marker='o', label='_nolegend_')
plt.scatter(sizes, bucket, color='red', marker='o', label='_nolegend_')

# Προσαρμογή άξονα X ώστε να δείχνει συγκεκριμένες τιμές
plt.xticks(sizes, [f"{size:,}" for size in sizes], rotation=45, fontsize=10)  # Περιστροφή και προσαρμογή μεγέθους
  # Προσθήκη κόμματος στις χιλιάδες

plt.title("Αντιγραφές")
plt.xlabel("Αριθμός Στοιχείων")
plt.ylabel("Αριθμός Αντιγραφών")
plt.legend()
plt.grid(True)

plt.show()