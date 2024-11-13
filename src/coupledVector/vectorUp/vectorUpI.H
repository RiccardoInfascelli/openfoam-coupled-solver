#ifndef vectorUpI_H
#define vectorUpI_H

namespace Foam {

   /* Accesses we want:
       z[0] = vector
       z[1] = scalar

       z.x()
       z.y()
       z.z()
       z.p()
   */
   template<>
   auto& VectorUp::operator[](const label i) {
        if (i == 0) {
            return v_.get<0>(v_);
        } else if (i == 1) {
            return v_.get<1>(v_);
        } else {
            static_assert(i < SIZE, "Index out of bounds");
        }
    }

   template<>
    const auto& VectorUp::operator[](const label i) const {
        if (i == 0) {
            return v_.get<0>(v_); // vector
        } else if (i == 1) {
            return v_.get<1>(v_); // scalar
        } else {
            static_assert(i < SIZE, "Index out of bounds");
        }
    }

   template<>
    scalar VectorUp::x() const {
        return v_.get<0>(v_).x();
    }

   template<>
    scalar VectorUp::y() const {
        return v_.get<0>(v_).y();
    }

   template<>
    scalar VectorUp::z() const {
        return v_.get<0>(v_).z();
    }

   template<>
    scalar VectorUp::p() const {
        return v_.get<1>(v_);
    }
} // end namespace Foam
#endif
