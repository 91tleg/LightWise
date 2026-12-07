#ifndef SRC_COMMON_UTILS_MATH_KALMAN1D_HPP
#define SRC_COMMON_UTILS_MATH_KALMAN1D_HPP

namespace filter
{

/* Scalar Kalman filter, random-walk process model. */
class Kalman1D
{
public:
    constexpr explicit Kalman1D( float processVariance ) noexcept
        : processVariance_ { processVariance }
    {
    }

    void reset( float measurement, float measurementVariance ) noexcept
    {
        estimate_ = measurement;
        estimateVariance_ = measurementVariance;
        initialized_ = true;
    }

    void predict() noexcept { estimateVariance_ += processVariance_; }

    /* Normalized innovation squared for a candidate measurement */
    float normalizedInnovationSquared( float measurement,
                                       float measurementVariance ) const noexcept
    {
        const float innovation { measurement - estimate_ };
        return ( innovation * innovation ) /
               ( estimateVariance_ + measurementVariance );
    }

    void update( float measurement, float measurementVariance ) noexcept
    {
        const float gain { estimateVariance_ /
                           ( estimateVariance_ + measurementVariance ) };
        estimate_ += gain * ( measurement - estimate_ );
        estimateVariance_ *= ( 1.0f - gain );
    }

    /* Widen uncertainty so a real step change is accepted quickly */
    void inflateVariance( float extraVariance ) noexcept
    {
        estimateVariance_ += extraVariance;
    }

    float estimate() const noexcept { return estimate_; }
    float estimateVariance() const noexcept { return estimateVariance_; }
    bool  initialized() const noexcept { return initialized_; }

private:
    float processVariance_;
    float estimate_ { 0.0f };
    float estimateVariance_ { 0.0f };
    bool  initialized_ { false };
};

} /* namespace filter */

#endif /* SRC_COMMON_UTILS_MATH_KALMAN1D_HPP */
